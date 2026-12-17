#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <string_view>

#include <roo/exception.h>
#include <roo/io/embedded_file_system.h>
#include <roo/io/file_system.h>
#include <roo/io/read_stream.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using ReadStreamBang = RooTest::RuntimeTestFixture;

namespace
{
  constexpr std::array<Roo::EmbeddedFile, 1> files{{{"asset.bin", {"\0\xff*c", 4}}}};

  class ForwardOnlyStream final : public Roo::ReadStream
  {
   public:
    std::size_t read(std::span<std::byte> bytes) override
    {
      if (bytes.empty() || consumed)
      {
        return 0;
      }
      bytes[0] = std::byte{42};
      consumed = true;
      return 1;
    }

   private:
    bool consumed = false;
  };

  class ForwardOnlyFileSystem final : public Roo::FileSystem
  {
   public:
    const std::string read(const std::string&) override { return {}; }

    std::unique_ptr<Roo::ReadStream> open_read(const std::string&) override
    {
      return std::make_unique<ForwardOnlyStream>();
    }
  };
} // namespace

TEST_F(ReadStreamBang, reads_binary_chunks_until_nil)
{
  Roo::EmbeddedFileSystem embedded(files);
  auto& rt = use_runtime_with(embedded);

  EXPECT_EQ(rt.eval(R"((let [input (roo.io/open-read! "asset.bin")]
                      [(roo.io/stream-size! input)
                       (roo.io/read-bytes! input 2)
                       (roo.io/read-bytes! input 8)
                       (roo.io/read-bytes! input 1)]))")
              ->to_string(),
            "[4 [0 255] [42 99] nil]");
}

TEST_F(ReadStreamBang, seeks_and_reads_again_after_eof)
{
  Roo::EmbeddedFileSystem embedded(files);
  auto& rt = use_runtime_with(embedded);

  EXPECT_EQ(rt.eval(R"((let [input (roo.io/open-read! "asset.bin")]
                      [(roo.io/seek! input 0 :end)
                       (roo.io/read-bytes! input 1)
                       (roo.io/seek! input -2 :current)
                       (roo.io/read-bytes! input 2)
                       (roo.io/seek! input 0 :start)
                       (roo.io/read-bytes! input 1)]))")
              ->to_string(),
            "[4 nil 2 [42 99] 0 [0]]");
}

TEST_F(ReadStreamBang, rejects_zero_and_fractional_read_counts)
{
  Roo::EmbeddedFileSystem embedded(files);
  auto& rt = use_runtime_with(embedded);

  EXPECT_THROW(rt.eval(R"((roo.io/read-bytes! (roo.io/open-read! "asset.bin") 0))"),
               Roo::TypeError);
  EXPECT_THROW(rt.eval(R"((roo.io/read-bytes! (roo.io/open-read! "asset.bin") -1))"),
               Roo::TypeError);
  EXPECT_THROW(rt.eval(R"((roo.io/read-bytes! (roo.io/open-read! "asset.bin") 1.5))"),
               Roo::TypeError);
}

TEST_F(ReadStreamBang, close_affects_aliases_and_is_idempotent)
{
  Roo::EmbeddedFileSystem embedded(files);
  auto& rt = use_runtime_with(embedded);

  EXPECT_EQ(rt.eval(R"((let [input (roo.io/open-read! "asset.bin")
                            alias input]
                      (roo.io/close! input)
                      (roo.io/close! alias)))")
              ->to_string(),
            "nil");
  EXPECT_THROW(rt.eval(R"((let [input (roo.io/open-read! "asset.bin")
                               alias input]
                          (roo.io/close! input)
                          (roo.io/read-bytes! alias 1)))"),
               Roo::IOException);
}

TEST_F(ReadStreamBang, rejects_other_native_values_and_invalid_seek_origin)
{
  Roo::EmbeddedFileSystem embedded(files);
  auto& rt = use_runtime_with(embedded);

  EXPECT_THROW(rt.eval("(roo.io/close! 42)"), Roo::TypeError);
  EXPECT_THROW(rt.eval(R"((roo.io/seek! (roo.io/open-read! "asset.bin") 0 :middle))"),
               Roo::TypeError);
}

TEST_F(ReadStreamBang, returns_nil_for_unknown_size_and_rejects_unsupported_seek)
{
  ForwardOnlyFileSystem fs;
  auto& rt = use_runtime_with(fs);

  EXPECT_EQ(rt.eval(R"((let [input (roo.io/open-read! "data")]
                      [(roo.io/stream-size! input)
                       (roo.io/read-bytes! input 5)
                       (roo.io/read-bytes! input 5)]))")
              ->to_string(),
            "[nil [42] nil]");
  EXPECT_THROW(rt.eval(R"((roo.io/seek! (roo.io/open-read! "data") 0 :start))"),
               Roo::IOException);
}
