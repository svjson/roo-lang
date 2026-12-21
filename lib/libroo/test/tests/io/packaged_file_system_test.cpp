#include <array>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <memory>
#include <random>
#include <string_view>
#include <vector>

#include <roo/exception.h>
#include <roo/io/dir_root_file_system.h>
#include <roo/io/packaged_file_system.h>
#include <roo/io/read_stream.h>

#include <gtest/gtest.h>

namespace
{
  class ReadOnlyDistribution : public Roo::FileSystem
  {
   public:
    explicit ReadOnlyDistribution(const std::filesystem::path& root)
      : files(root.string())
    {
    }

    const std::string read(const std::string& path) override { return files.read(path); }
    std::unique_ptr<Roo::ReadStream> open_read(const std::string& path) override
    {
      return files.open_read(path);
    }
    Roo::FileSystemStat stat(const std::string& path) override { return files.stat(path); }
    std::vector<Roo::DirectoryEntry> list_directory(const std::string& path) override
    {
      return files.list_directory(path);
    }

   private:
    Roo::DirRootFileSystem files;
  };
}

TEST(PackagedFileSystem, uses_host_distribution_without_writing_to_it)
{
  const auto root = std::filesystem::temp_directory_path() /
                    ("roo-host-distribution-" + std::to_string(std::random_device{}()));
  const auto packaged = root / "distribution";
  const auto ordinary = root / "ordinary";
  std::filesystem::create_directories(packaged / "assets");
  std::filesystem::create_directories(ordinary / "assets");
  std::ofstream(packaged / "assets/data.txt") << "packaged";
  std::ofstream(ordinary / "assets/data.txt") << "shadow";
  Roo::PackagedFileSystem fs(std::make_unique<ReadOnlyDistribution>(packaged),
                             {"assets/data.txt"}, {},
                             std::make_unique<Roo::DirRootFileSystem>(ordinary.string()));

  EXPECT_EQ(fs.read("assets/data.txt"), "packaged");
  EXPECT_EQ(fs.read("assets/../assets/data.txt"), "packaged");
  EXPECT_EQ(fs.open_read("assets/data.txt")->size(), 8u);
  EXPECT_TRUE(fs.is_file("assets/data.txt"));
  EXPECT_TRUE(fs.exists("assets/../assets/data.txt"));
  EXPECT_TRUE(fs.is_directory("assets"));
  EXPECT_EQ(fs.list_directory("assets").size(), 1u);
  EXPECT_THROW(fs.write("assets/data.txt", "changed"), Roo::IOException);
  EXPECT_THROW(fs.absolute_path("assets/data.txt"), Roo::IOException);
  fs.write("assets/save.txt", "progress");
  EXPECT_EQ(fs.read("assets/save.txt"), "progress");
  std::filesystem::remove(packaged / "assets/data.txt");
  EXPECT_THROW(fs.read("assets/data.txt"), Roo::IOException);
  EXPECT_EQ(fs.read("assets/save.txt"), "progress");
  std::filesystem::remove_all(root);
}

TEST(PackagedFileSystem, reads_declared_binary_file_and_never_uses_cwd_fallback)
{
  const auto root = std::filesystem::temp_directory_path() /
                    ("roo-packaged-files-" + std::to_string(std::random_device{}()));
  const auto packaged = root / "distribution";
  const auto ordinary = root / "working";
  std::filesystem::create_directories(packaged / "assets");
  std::filesystem::create_directories(ordinary / "assets");
  {
    std::ofstream output(packaged / "assets/image.dat", std::ios::binary);
    output.write("\0\1\2", 3);
  }
  std::ofstream(ordinary / "assets/image.dat") << "from cwd";
  std::ofstream(ordinary / "ordinary.txt") << "ordinary";
  Roo::PackagedFileSystem fs(packaged,
                             {"assets/image.dat"},
                             std::make_unique<Roo::DirRootFileSystem>(ordinary.string()));

  EXPECT_EQ(fs.read("assets/image.dat"), std::string("\0\1\2", 3));
  auto packaged_stream = fs.open_read("assets/image.dat");
  std::array<std::byte, 3> bytes{};
  EXPECT_EQ(packaged_stream->read(bytes), 3u);
  EXPECT_EQ(bytes[0], std::byte{0});
  EXPECT_EQ(bytes[1], std::byte{1});
  EXPECT_EQ(bytes[2], std::byte{2});
  auto ordinary_stream = fs.open_read("ordinary.txt");
  EXPECT_EQ(ordinary_stream->read(bytes), 3u);
  EXPECT_EQ(bytes[0], std::byte{'o'});
  EXPECT_EQ(fs.read("ordinary.txt"), "ordinary");
  EXPECT_TRUE(fs.is_file("assets/image.dat"));
  EXPECT_TRUE(fs.is_directory("assets"));
  ASSERT_EQ(fs.list_directory("assets").size(), 1u);
  std::filesystem::remove(packaged / "assets/image.dat");
  EXPECT_THROW(fs.read("assets/image.dat"), Roo::IOException);
  EXPECT_THROW(fs.open_read("assets/image.dat"), Roo::IOException);
  EXPECT_FALSE(fs.exists("assets/image.dat"));
  EXPECT_TRUE(fs.list_directory("assets").empty());
  std::filesystem::remove_all(root);
}

TEST(PackagedFileSystem, mutates_declared_disk_paths_without_changing_cwd_files)
{
  const auto root = std::filesystem::temp_directory_path() /
                    ("roo-packaged-mutations-" + std::to_string(std::random_device{}()));
  const auto packaged = root / "distribution";
  const auto ordinary = root / "working";
  std::filesystem::create_directories(packaged / "assets");
  std::filesystem::create_directories(ordinary / "assets");
  std::ofstream(packaged / "assets/data.txt") << "installed";
  std::ofstream(ordinary / "assets/data.txt") << "shadow";
  std::ofstream(ordinary / "source.txt") << "ordinary";
  Roo::DirRootFileSystem cwd(ordinary.string());
  Roo::PackagedFileSystem fs(packaged,
                             {"assets/data.txt"},
                             std::make_unique<Roo::DirRootFileSystem>(ordinary.string()));

  fs.write("assets/data.txt", "updated");
  EXPECT_EQ(fs.read("assets/data.txt"), "updated");
  EXPECT_EQ(cwd.read("assets/data.txt"), "shadow");
  fs.write_atomically("assets/data.txt", "atomic");
  EXPECT_EQ(fs.read("assets/data.txt"), "atomic");
  fs.copy_file("source.txt", "assets/data.txt");
  EXPECT_EQ(fs.read("assets/data.txt"), "ordinary");
  fs.copy_file("assets/data.txt", "copy.txt");
  EXPECT_EQ(cwd.read("copy.txt"), "ordinary");

  fs.remove_tree("assets/data.txt");
  EXPECT_FALSE(fs.exists("assets/data.txt"));
  EXPECT_THROW(fs.read("assets/data.txt"), Roo::IOException);
  EXPECT_TRUE(fs.list_directory("assets").empty());
  fs.create_symlink("source.txt", "assets/data.txt");
  EXPECT_TRUE(fs.is_symlink("assets/data.txt"));
  EXPECT_EQ(fs.read_symlink("assets/data.txt"), (ordinary / "source.txt").string());
  EXPECT_EQ(fs.read("assets/data.txt"), "ordinary");
  ASSERT_EQ(fs.list_directory("assets").size(), 1u);
  EXPECT_TRUE(fs.list_directory("assets").front().symlink);

  fs.remove_tree("assets");
  EXPECT_FALSE(fs.exists("assets"));
  EXPECT_FALSE(fs.exists("assets/data.txt"));
  EXPECT_EQ(fs.create_directory("assets"), (packaged / "assets").string());
  fs.write("assets/data.txt", "recreated");
  EXPECT_EQ(fs.read("assets/data.txt"), "recreated");
  fs.create_symlink("assets/data.txt", "linked.txt");
  EXPECT_EQ(cwd.read("linked.txt"), "recreated");
  EXPECT_EQ(cwd.read("assets/data.txt"), "shadow");
  fs.write("assets/new.txt", "ordinary child");
  EXPECT_EQ(cwd.read("assets/new.txt"), "ordinary child");
  EXPECT_FALSE(std::filesystem::exists(packaged / "assets/new.txt"));
  std::filesystem::remove_all(root);
}

TEST(PackagedFileSystem, mixes_embedded_and_disk_resources_without_shadowing)
{
  const auto root = std::filesystem::temp_directory_path() /
                    ("roo-mixed-resources-" + std::to_string(std::random_device{}()));
  const auto packaged = root / "distribution";
  const auto ordinary = root / "working";
  std::filesystem::create_directories(packaged / "assets");
  std::filesystem::create_directories(ordinary / "assets");
  std::ofstream(packaged / "assets/disk.txt") << "disk";
  std::ofstream(ordinary / "assets/baked.dat") << "shadow";
  const std::array<Roo::EmbeddedFile, 1> embedded{
    {{"assets/baked.dat", std::string_view("\0\377x", 3)}}};
  Roo::PackagedFileSystem fs(packaged,
                             {"assets/disk.txt"},
                             embedded,
                             std::make_unique<Roo::DirRootFileSystem>(ordinary.string()));

  EXPECT_EQ(fs.read("assets/baked.dat"), std::string("\0\377x", 3));
  auto stream = fs.open_read("assets/baked.dat");
  std::array<std::byte, 3> bytes{};
  EXPECT_EQ(stream->read(bytes), 3u);
  EXPECT_EQ(bytes[0], std::byte{0});
  EXPECT_EQ(bytes[1], std::byte{255});
  EXPECT_EQ(bytes[2], std::byte{'x'});
  EXPECT_EQ(fs.read("assets/disk.txt"), "disk");
  EXPECT_EQ(fs.read((ordinary / "assets/baked.dat").string()), "shadow");
  EXPECT_TRUE(fs.is_file("assets/baked.dat"));
  EXPECT_TRUE(fs.is_directory("assets"));
  EXPECT_EQ(fs.stat("assets/baked.dat").size, 3u);
  const auto entries = fs.list_directory("assets");
  ASSERT_EQ(entries.size(), 2u);
  EXPECT_EQ(entries[0].name, "baked.dat");
  EXPECT_EQ(entries[1].name, "disk.txt");

  fs.write("assets/disk.txt", "updated");
  EXPECT_EQ(fs.read("assets/disk.txt"), "updated");
  EXPECT_THROW(fs.write("assets/baked.dat", "replacement"), Roo::IOException);
  EXPECT_THROW(fs.write_atomically("assets/baked.dat", "replacement"), Roo::IOException);
  EXPECT_THROW(fs.remove_tree("assets/baked.dat"), Roo::IOException);
  EXPECT_THROW(fs.absolute_path("assets/baked.dat"), Roo::IOException);
  fs.copy_file("assets/baked.dat", "copy.dat");
  EXPECT_EQ(fs.read("copy.dat"), std::string("\0\377x", 3));
  EXPECT_EQ(fs.read("assets/baked.dat"), std::string("\0\377x", 3));
  std::filesystem::remove_all(root);
}

TEST(PackagedFileSystem, exposes_virtual_embedded_directories)
{
  const auto root = std::filesystem::temp_directory_path() /
                    ("roo-virtual-resources-" + std::to_string(std::random_device{}()));
  const auto packaged = root / "distribution";
  const auto ordinary = root / "working";
  std::filesystem::create_directories(packaged);
  std::filesystem::create_directories(ordinary);
  const std::array<Roo::EmbeddedFile, 1> embedded{{{"assets/baked.txt", "baked"}}};
  Roo::PackagedFileSystem fs(packaged,
                             {},
                             embedded,
                             std::make_unique<Roo::DirRootFileSystem>(ordinary.string()));

  EXPECT_TRUE(fs.is_directory("assets"));
  EXPECT_TRUE(fs.is_file("assets/baked.txt"));
  EXPECT_EQ(fs.read("assets/baked.txt"), "baked");
  const auto root_entries = fs.list_directory(".");
  ASSERT_EQ(root_entries.size(), 1u);
  EXPECT_EQ(root_entries[0].name, "assets");
  const auto entries = fs.list_directory("assets");
  ASSERT_EQ(entries.size(), 1u);
  EXPECT_EQ(entries[0].name, "baked.txt");
  EXPECT_EQ(entries[0].type, Roo::FileSystemEntryType::FILE);
  EXPECT_THROW(fs.remove_tree("assets"), Roo::IOException);
  EXPECT_FALSE(std::filesystem::exists(ordinary / "assets"));
  std::filesystem::remove_all(root);
}
