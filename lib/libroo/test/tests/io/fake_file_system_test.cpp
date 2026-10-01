#include "fake_file_system.h"

#include <gtest/gtest.h>
#include <roo/exception.h>

namespace
{
  class FakeFileSystemTest : public testing::Test
  {
   protected:
    RooTest::FakeFileSystem fs;
  };
} // namespace

TEST_F(FakeFileSystemTest, starts_empty)
{
  for (const auto& path : {std::string("/"), fs.current_directory(),
                           fs.home_directory(), fs.tmp_dir()})
  {
    EXPECT_FALSE(fs.exists(path));
    EXPECT_FALSE(fs.is_directory(path));
    EXPECT_FALSE(fs.stat(path).exists);
  }
  EXPECT_THROW(fs.create_directory("new"), Roo::IOException);
  EXPECT_FALSE(fs.exists(fs.current_directory()));
}

TEST_F(FakeFileSystemTest, empty_directories_have_metadata_and_appear_in_listings)
{
  fs.create_directory(fs.current_directory(), true);
  const auto path = fs.create_directory("empty");
  EXPECT_EQ(path, "/fake/empty");
  EXPECT_TRUE(fs.exists(path));
  EXPECT_TRUE(fs.is_directory("empty/"));
  EXPECT_FALSE(fs.is_file(path));
  EXPECT_TRUE(fs.stat(path).exists);
  EXPECT_EQ(fs.stat(path).type, Roo::FileSystemEntryType::DIRECTORY);
  EXPECT_TRUE(fs.list_directory(path).empty());
  const auto entries = fs.list_directory(".");
  ASSERT_EQ(entries.size(), 1);
  EXPECT_EQ(entries[0].name, "empty");
  EXPECT_EQ(entries[0].path, "empty");
  EXPECT_EQ(entries[0].type, Roo::FileSystemEntryType::DIRECTORY);
  EXPECT_FALSE(entries[0].symlink);
}

TEST_F(FakeFileSystemTest, creates_missing_parents_when_requested)
{
  Roo::FileSystem& filesystem = fs;
  const auto path = filesystem.create_directory("parent/nested/child", true);
  EXPECT_EQ(path, "/fake/parent/nested/child");
  EXPECT_TRUE(fs.is_directory("parent"));
  EXPECT_TRUE(fs.is_directory("parent/nested"));
  EXPECT_TRUE(fs.is_directory(path));
  EXPECT_TRUE(fs.list_directory(path).empty());
}

TEST_F(FakeFileSystemTest, root_can_be_created_explicitly)
{
  EXPECT_EQ(fs.create_directory("/", true), "/");
  EXPECT_TRUE(fs.is_directory("/"));
  EXPECT_FALSE(fs.exists(fs.current_directory()));
  EXPECT_EQ(fs.create_directory(fs.current_directory()), fs.current_directory());
}

TEST_F(FakeFileSystemTest, returned_paths_and_relative_paths_address_the_same_entries)
{
  fs.create_directory(fs.current_directory(), true);
  const auto path = fs.create_directory("work");
  fs.write(path + "/data", "contents");
  EXPECT_EQ(fs.read("work/data"), "contents");
  fs.write_atomically("work/data", "updated");
  EXPECT_EQ(fs.get_file(path + "/data"), "updated");
  fs.copy_file("work/data", path + "/copy");
  EXPECT_EQ(fs.read("work/copy"), "updated");
  EXPECT_EQ(fs.list_directory(path).size(), 2);
  fs.remove_tree(path);
  EXPECT_FALSE(fs.exists("work"));
  EXPECT_FALSE(fs.has_file("work/data"));
  EXPECT_TRUE(fs.list_directory(".").empty());
}

TEST_F(FakeFileSystemTest, insertion_creates_parents_that_survive_removing_the_last_child)
{
  fs.add_file("added/nested/file", "a");
  fs.write("written/nested/file", "b");
  fs.write_atomically("atomic/nested/file", "c");
  fs.copy_file("added/nested/file", "copied/nested/file");
  fs.create_symlink("missing", "linked/nested/file");
  for (const auto* directory : {"added", "written", "atomic", "copied", "linked"})
  {
    const auto parent = std::string(directory) + "/nested";
    EXPECT_TRUE(fs.is_directory(parent));
    fs.remove_tree(parent + "/file");
    EXPECT_TRUE(fs.is_directory(parent));
    EXPECT_TRUE(fs.list_directory(parent).empty());
    fs.remove_tree(directory);
    EXPECT_FALSE(fs.exists(parent));
  }
}

TEST_F(FakeFileSystemTest, mkdir_rejects_existing_entries_without_changing_them)
{
  fs.create_directory(fs.current_directory(), true);
  fs.create_directory("directory");
  fs.add_file("file", "preserved");
  fs.create_symlink("directory", "link");
  fs.create_symlink("missing", "dangling");
  for (const auto* path : {"directory", "file", "link", "dangling", ".", "/"})
  {
    EXPECT_THROW(fs.create_directory(path), Roo::IOException);
    EXPECT_THROW(fs.create_directory(path, true), Roo::IOException);
  }
  EXPECT_TRUE(fs.is_directory("directory"));
  EXPECT_EQ(fs.read("file"), "preserved");
  EXPECT_EQ(fs.read_symlink("link"), "directory");
  EXPECT_TRUE(fs.is_symlink("dangling"));
}

TEST_F(FakeFileSystemTest, mkdir_requires_an_existing_directory_parent)
{
  EXPECT_THROW(fs.create_directory("missing/child"), Roo::IOException);
  EXPECT_FALSE(fs.exists("missing"));
  fs.add_file("file", "preserved");
  EXPECT_THROW(fs.create_directory("file/child"), Roo::IOException);
  EXPECT_THROW(fs.create_directory("file/child", true), Roo::IOException);
  EXPECT_EQ(fs.read("file"), "preserved");
  fs.create_directory("parent");
  EXPECT_EQ(fs.create_directory("parent/child"), "/fake/parent/child");
}

TEST_F(FakeFileSystemTest, mkdir_rejects_empty_and_embedded_nul_paths)
{
  EXPECT_THROW(fs.create_directory(""), Roo::IOException);
  EXPECT_THROW(fs.create_directory(std::string("dir\0name", 8)), Roo::IOException);
  EXPECT_FALSE(fs.exists("."));
}

TEST_F(FakeFileSystemTest, directories_are_populated_explicitly)
{
  for (const auto& directory : {fs.current_directory(), fs.home_directory(), fs.tmp_dir()})
  {
    EXPECT_FALSE(fs.is_directory(directory));
    fs.create_directory(directory, true);
    EXPECT_TRUE(fs.is_directory(directory));
    EXPECT_TRUE(fs.is_directory(fs.create_directory(directory + "/new")));
  }
}

TEST_F(FakeFileSystemTest, directory_symlinks_resolve_children_without_owning_the_target)
{
  fs.create_directory("target", true);
  fs.create_symlink("target", "link");
  EXPECT_EQ(fs.create_directory("link/child"), "/fake/target/child");
  EXPECT_EQ(fs.create_directory("link/nested/child", true), "/fake/target/nested/child");
  fs.remove_tree("link/nested");
  fs.write("link/child/data", "preserved");
  EXPECT_EQ(fs.read("target/child/data"), "preserved");
  const auto entries = fs.list_directory("link");
  ASSERT_EQ(entries.size(), 1);
  EXPECT_EQ(entries[0].path, "link/child");
  EXPECT_EQ(entries[0].type, Roo::FileSystemEntryType::DIRECTORY);
  fs.remove_tree("link");
  EXPECT_FALSE(fs.exists("link"));
  EXPECT_EQ(fs.read("target/child/data"), "preserved");
}

TEST_F(FakeFileSystemTest, removing_a_tree_removes_nested_directories_and_links)
{
  fs.create_directory("tree", true);
  fs.create_directory("tree/empty");
  fs.add_file("outside/data", "preserved");
  fs.create_symlink("outside", "tree/link");
  fs.remove_tree("tree");
  EXPECT_FALSE(fs.exists("tree"));
  EXPECT_FALSE(fs.exists("tree/empty"));
  EXPECT_FALSE(fs.is_symlink("tree/link"));
  EXPECT_EQ(fs.read("outside/data"), "preserved");
}

TEST_F(FakeFileSystemTest, files_cannot_replace_directories_or_become_parents)
{
  fs.create_directory("directory", true);
  EXPECT_THROW(fs.write("directory", "data"), Roo::IOException);
  EXPECT_THROW(fs.add_file("directory", "data"), Roo::IOException);
  fs.add_file("file", "preserved");
  EXPECT_THROW(fs.write("file/child", "data"), Roo::IOException);
  EXPECT_TRUE(fs.is_directory("directory"));
  EXPECT_EQ(fs.read("file"), "preserved");
}
