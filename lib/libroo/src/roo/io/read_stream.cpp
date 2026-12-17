#include "roo/io/read_stream.h"

namespace Roo
{
  std::optional<std::uint64_t> ReadStream::seek(std::int64_t, SeekOrigin)
  {
    return std::nullopt;
  }

  std::optional<std::uint64_t> ReadStream::size() const
  {
    return std::nullopt;
  }
} // namespace Roo
