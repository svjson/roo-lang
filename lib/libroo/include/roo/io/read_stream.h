#ifndef ROO__IO__READ_STREAM_H
#define ROO__IO__READ_STREAM_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace Roo
{
  enum class SeekOrigin
  {
    START,
    CURRENT,
    END
  };

  /** Read bytes from an owned input source. */
  class ReadStream
  {
   public:
    virtual ~ReadStream() = default;

    /** Read up to the buffer size, returning zero at end of input. */
    virtual std::size_t read(std::span<std::byte> buffer) = 0;

    /** Seek and return the new position, or nullopt if seeking is unsupported. */
    virtual std::optional<std::uint64_t> seek(std::int64_t offset, SeekOrigin origin);

    /** Return the input size, or nullopt if it is unknown. */
    virtual std::optional<std::uint64_t> size() const;
  };
} // namespace Roo

#endif
