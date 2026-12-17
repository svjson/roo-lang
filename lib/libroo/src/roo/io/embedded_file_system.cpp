#include "roo/io/embedded_file_system.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include <roo/exception.h>
#include <roo/io/read_stream.h>

namespace Roo
{
  namespace
  {
    class MemoryReadStream : public ReadStream
    {
      std::string contents;
      std::uint64_t cursor = 0;

     public:
      explicit MemoryReadStream(std::string contents)
        : contents(std::move(contents))
      {
      }

      std::size_t read(std::span<std::byte> buffer) override
      {
        if (buffer.empty() || cursor >= contents.size()) return 0;
        const auto count =
          std::min(buffer.size(), contents.size() - static_cast<std::size_t>(cursor));
        std::memcpy(buffer.data(), contents.data() + cursor, count);
        cursor += count;
        return count;
      }

      std::optional<std::uint64_t> seek(std::int64_t offset, SeekOrigin origin) override
      {
        const std::uint64_t base = origin == SeekOrigin::START     ? 0
                                   : origin == SeekOrigin::CURRENT ? cursor
                                                                   : contents.size();
        if (offset >= 0)
        {
          const auto delta = static_cast<std::uint64_t>(offset);
          if (delta > std::numeric_limits<std::uint64_t>::max() - base)
          {
            throw IOException("Memory stream seek exceeds supported position.");
          }
          cursor = base + delta;
        }
        else
        {
          const auto delta = static_cast<std::uint64_t>(-(offset + 1)) + 1;
          if (delta > base) throw IOException("Memory stream seek precedes input.");
          cursor = base - delta;
        }
        return cursor;
      }

      std::optional<std::uint64_t> size() const override { return contents.size(); }
    };

    std::string normalize_path(std::string_view path)
    {
      return std::filesystem::path(path).lexically_normal().generic_string();
    }
  } // namespace

  EmbeddedFileSystem::EmbeddedFileSystem(std::span<const EmbeddedFile> files)
  {
    this->files.reserve(files.size());
    for (const auto& file : files)
    {
      this->files.insert_or_assign(normalize_path(file.path), file.contents);
    }
  }

  const std::string EmbeddedFileSystem::read(const std::string& file_name)
  {
    const auto file = files.find(normalize_path(file_name));
    if (file == files.end())
    {
      throw IOException("Embedded file not found: '" + file_name + "'");
    }
    return std::string(file->second);
  }

  std::unique_ptr<ReadStream> EmbeddedFileSystem::open_read(const std::string& file_name)
  {
    const auto file = files.find(normalize_path(file_name));
    if (file == files.end())
    {
      throw IOException("Embedded file not found: '" + file_name + "'");
    }
    return std::make_unique<MemoryReadStream>(std::string(file->second));
  }
} // namespace Roo
