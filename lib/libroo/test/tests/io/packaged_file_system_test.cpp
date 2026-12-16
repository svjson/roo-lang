#include <filesystem>
#include <fstream>
#include <memory>
#include <random>
#include <vector>

#include <roo/exception.h>
#include <roo/io/dir_root_file_system.h>
#include <roo/io/packaged_file_system.h>

#include <gtest/gtest.h>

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
  EXPECT_EQ(fs.read("ordinary.txt"), "ordinary");
  EXPECT_TRUE(fs.is_file("assets/image.dat"));
  EXPECT_TRUE(fs.is_directory("assets"));
  ASSERT_EQ(fs.list_directory("assets").size(), 1u);
  std::filesystem::remove(packaged / "assets/image.dat");
  EXPECT_THROW(fs.read("assets/image.dat"), Roo::IOException);
  EXPECT_FALSE(fs.exists("assets/image.dat"));
  std::filesystem::remove_all(root);
}
