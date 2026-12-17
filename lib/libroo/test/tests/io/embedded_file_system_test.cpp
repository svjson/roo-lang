#include <array>
#include <cstddef>
#include <memory>
#include <string_view>

#include <roo/exception.h>
#include <roo/io/embedded_file_system.h>
#include <roo/io/read_stream.h>

#include <gtest/gtest.h>

TEST(EmbeddedFileSystem, stream_owns_binary_contents_after_file_system_is_destroyed)
{
  constexpr std::array<Roo::EmbeddedFile, 1> files{{{"asset.bin", {"\0\1X", 3}}}};
  std::unique_ptr<Roo::ReadStream> input;
  {
    Roo::EmbeddedFileSystem fs(files);
    input = fs.open_read("asset.bin");
  }

  ASSERT_EQ(input->size(), 3u);
  std::array<std::byte, 4> bytes{};
  EXPECT_EQ(input->read(bytes), 3u);
  EXPECT_EQ(bytes[0], std::byte{0});
  EXPECT_EQ(bytes[1], std::byte{1});
  EXPECT_EQ(bytes[2], std::byte{'X'});
  EXPECT_EQ(input->read(bytes), 0u);
  EXPECT_EQ(input->seek(-2, Roo::SeekOrigin::CURRENT), 1u);
  EXPECT_EQ(input->read(bytes), 2u);
  EXPECT_EQ(bytes[0], std::byte{1});
  EXPECT_EQ(bytes[1], std::byte{'X'});
  EXPECT_THROW(input->seek(-4, Roo::SeekOrigin::START), Roo::IOException);
}
