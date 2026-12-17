#include <array>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <memory>
#include <random>

#include <roo/exception.h>
#include <roo/io/dir_root_file_system.h>
#include <roo/io/read_stream.h>

#include <gtest/gtest.h>

namespace
{
  class DirRootFileSystemTest : public testing::Test
  {
   protected:
    std::filesystem::path root;
    bool created = false;

    void SetUp() override
    {
      root = std::filesystem::temp_directory_path() /
             ("roo-directory-tests-" + std::to_string(std::random_device{}()));
      created = std::filesystem::create_directory(root);
      ASSERT_TRUE(created);
    }

    void TearDown() override
    {
      if (created) std::filesystem::remove_all(root);
    }
  };
} // namespace

TEST_F(DirRootFileSystemTest, creates_one_directory_and_returns_its_canonical_path)
{
  Roo::DirRootFileSystem fs(root.string());
  const auto path = fs.create_directory("new-directory");
  EXPECT_EQ(path, (std::filesystem::canonical(root) / "new-directory").generic_string());
  EXPECT_TRUE(std::filesystem::is_directory(path));
  EXPECT_TRUE(std::filesystem::is_empty(path));
}

TEST_F(DirRootFileSystemTest, opens_binary_stream_on_load_path)
{
  {
    std::ofstream output(root / "data.bin", std::ios::binary);
    output.write("A\0B", 3);
  }
  std::unique_ptr<Roo::ReadStream> input;
  {
    Roo::DirRootFileSystem fs({(root / "missing").string(), root.string()});
    input = fs.open_read("data.bin");
  }

  ASSERT_EQ(input->size(), 3u);
  std::array<std::byte, 2> bytes{};
  EXPECT_EQ(input->read(bytes), 2u);
  EXPECT_EQ(bytes[0], std::byte{'A'});
  EXPECT_EQ(bytes[1], std::byte{0});
  EXPECT_EQ(input->read(bytes), 1u);
  EXPECT_EQ(bytes[0], std::byte{'B'});
  EXPECT_EQ(input->read(bytes), 0u);
  EXPECT_EQ(input->seek(-1, Roo::SeekOrigin::END), 2u);
  EXPECT_EQ(input->read(bytes), 1u);
  EXPECT_EQ(bytes[0], std::byte{'B'});
  EXPECT_THROW(input->seek(-1, Roo::SeekOrigin::START), Roo::IOException);
  EXPECT_EQ(input->seek(0, Roo::SeekOrigin::START), 0u);
  EXPECT_EQ(input->read(bytes), 2u);
}

TEST_F(DirRootFileSystemTest, refuses_existing_directories_without_changing_contents)
{
  Roo::DirRootFileSystem fs(root.string());
  std::filesystem::create_directory(root / "existing");
  std::ofstream(root / "existing" / "keep.txt") << "keep";
  EXPECT_THROW(fs.create_directory("existing"), Roo::IOException);
  EXPECT_THROW(fs.create_directory("existing", true), Roo::IOException);
  EXPECT_TRUE(std::filesystem::exists(root / "existing" / "keep.txt"));
}

TEST_F(DirRootFileSystemTest, refuses_files_and_symlinks_including_dangling_links)
{
  Roo::DirRootFileSystem fs(root.string());
  std::ofstream(root / "file") << "keep";
  std::filesystem::create_directory(root / "directory");
  std::filesystem::create_directory_symlink(root / "directory", root / "link");
  std::filesystem::create_directory_symlink(root / "missing", root / "dangling");
  for (const auto* path : {"file", "link", "dangling"})
  {
    EXPECT_THROW(fs.create_directory(path), Roo::IOException) << path;
    EXPECT_THROW(fs.create_directory(path, true), Roo::IOException) << path;
  }
  EXPECT_TRUE(std::filesystem::is_symlink(root / "dangling"));
  EXPECT_FALSE(std::filesystem::exists(root / "missing"));
}

TEST_F(DirRootFileSystemTest, does_not_create_missing_parents)
{
  Roo::DirRootFileSystem fs(root.string());
  EXPECT_THROW(fs.create_directory("missing/child"), Roo::IOException);
  EXPECT_FALSE(std::filesystem::exists(root / "missing"));
}

TEST_F(DirRootFileSystemTest, resolves_parent_links_before_creating_the_directory)
{
  Roo::DirRootFileSystem fs(root.string());
  std::filesystem::create_directory(root / "parent");
  std::filesystem::create_directory_symlink(root / "parent", root / "alias");
  const auto path = fs.create_directory("alias/child");
  EXPECT_EQ(path, (std::filesystem::canonical(root / "parent") / "child").generic_string());
  const auto nested = fs.create_directory("alias/nested/child", true);
  EXPECT_EQ(nested,
            (std::filesystem::canonical(root / "parent") / "nested/child").generic_string());
  std::filesystem::remove(root / "alias");
  EXPECT_TRUE(std::filesystem::is_directory(path));
  EXPECT_TRUE(std::filesystem::is_directory(nested));
}

TEST_F(DirRootFileSystemTest, creates_missing_parents_when_requested)
{
  Roo::DirRootFileSystem fs(root.string());
  Roo::FileSystem& filesystem = fs;
  const auto path = filesystem.create_directory("parent/nested/child", true);
  EXPECT_EQ(path,
            (std::filesystem::canonical(root) / "parent/nested/child").generic_string());
  EXPECT_TRUE(std::filesystem::is_directory(root / "parent"));
  EXPECT_TRUE(std::filesystem::is_directory(root / "parent/nested"));
  EXPECT_TRUE(std::filesystem::is_empty(path));
}

TEST_F(DirRootFileSystemTest, refuses_file_parents_in_both_modes)
{
  Roo::DirRootFileSystem fs(root.string());
  std::ofstream(root / "file") << "keep";
  EXPECT_THROW(fs.create_directory("file/child"), Roo::IOException);
  EXPECT_THROW(fs.create_directory("file/child", true), Roo::IOException);
  EXPECT_TRUE(std::filesystem::is_regular_file(root / "file"));
  EXPECT_EQ(std::filesystem::file_size(root / "file"), 4);
}

TEST_F(DirRootFileSystemTest, rejects_empty_and_nul_containing_paths)
{
  Roo::DirRootFileSystem fs(root.string());
  EXPECT_THROW(fs.create_directory(""), Roo::IOException);
  EXPECT_THROW(fs.create_directory(std::string("new\0ignored", 11)), Roo::IOException);
  EXPECT_TRUE(std::filesystem::is_empty(root));
}
