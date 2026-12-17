#include "roo/lang/io/stream.h"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <roo/context.h>
#include <roo/exception.h>
#include <roo/host/object.h>
#include <roo/io/file_system.h>
#include <roo/io/read_stream.h>
#include <roo/runtime/value.h>
#include <roo/type.h>

namespace Roo
{
  namespace
  {
    const HostTypeRef READ_STREAM_TYPE("roo-read-stream");

    struct StreamHandle
    {
      std::unique_ptr<ReadStream> stream;

      explicit StreamHandle(std::unique_ptr<ReadStream> input)
        : stream(std::move(input))
      {
      }
    };

    NATIVE_ADAPTER(StreamHandleAdapter, StreamHandle);
    NATIVE_ADAPTER_IMPL(StreamHandleAdapter, StreamHandle, &READ_STREAM_TYPE);

    StreamHandle& stream_handle(const sptr_val& value)
    {
      if (value->type != Value::Type::NATIVE_OBJECT)
      {
        throw TypeError("Expected a binary read stream.");
      }
      auto adapter = std::dynamic_pointer_cast<StreamHandleAdapter>(value->nobj());
      if (!adapter)
      {
        throw TypeError("Expected a binary read stream.");
      }
      return adapter->get_object();
    }

    ReadStream& open_stream(const sptr_val& value)
    {
      auto& handle = stream_handle(value);
      if (!handle.stream)
      {
        throw IOException("Binary read stream is closed.");
      }
      return *handle.stream;
    }

    std::int64_t integer_arg(const sptr_val& value, const std::string& name)
    {
      const auto& number = value->num();
      if (number.num_type != Value::NumberType::INT &&
          number.num_type != Value::NumberType::LONG)
      {
        throw TypeError(name + " must be an integer.");
      }
      return static_cast<std::int64_t>(number.get_long());
    }

    sptr_val position_value(std::uint64_t position)
    {
      if (position > static_cast<std::uint64_t>(std::numeric_limits<long>::max()))
      {
        throw IOException("Binary read stream position exceeds Roo integer range.");
      }
      return Value::number(static_cast<long>(position));
    }
  } // namespace

  /** OpenReadBangFunction - roo.io/open-read! */
  FUNC_IMPL(OpenReadBangFunction,
            SIG((FN_ARGS((&Type::STRING)),
                 EXEC_DISPATCH(&OpenReadBangFunction::exec_open_read))))

  EXEC_BODY(OpenReadBangFunction, exec_open_read)
  {
    return StreamHandleAdapter::claim(
      std::make_unique<StreamHandle>(ctx.file_system().open_read(args[0]->str())));
  }

  /** ReadBytesBangFunction - roo.io/read-bytes! */
  FUNC_IMPL(ReadBytesBangFunction,
            SIG((FN_ARGS((&Type::ANY), (&Type::NUMBER)),
                 EXEC_DISPATCH(&ReadBytesBangFunction::exec_read_bytes))))

  EXEC_BODY(ReadBytesBangFunction, exec_read_bytes)
  {
    const auto count = integer_arg(args[1], "Read count");
    if (count <= 0 ||
        static_cast<std::uint64_t>(count) > std::numeric_limits<std::size_t>::max())
    {
      throw TypeError("Read count must be a positive supported size.");
    }

    std::vector<std::byte> bytes(static_cast<std::size_t>(count));
    const auto read_count = open_stream(args[0]).read(bytes);
    if (read_count == 0)
    {
      return Constant::NIL;
    }

    sptr_val_v values;
    values.reserve(read_count);
    for (std::size_t i = 0; i < read_count; ++i)
    {
      values.push_back(Value::number(std::to_integer<int>(bytes[i])));
    }
    return Value::vector(std::move(values));
  }

  /** SeekBangFunction - roo.io/seek! */
  FUNC_IMPL(SeekBangFunction,
            SIG((FN_ARGS((&Type::ANY), (&Type::NUMBER), (&Type::KEYWORD)),
                 EXEC_DISPATCH(&SeekBangFunction::exec_seek))))

  EXEC_BODY(SeekBangFunction, exec_seek)
  {
    const auto offset = integer_arg(args[1], "Seek offset");
    const std::string& origin_name = args[2]->str();
    SeekOrigin origin;
    if (origin_name == "start")
    {
      origin = SeekOrigin::START;
    }
    else if (origin_name == "current")
    {
      origin = SeekOrigin::CURRENT;
    }
    else if (origin_name == "end")
    {
      origin = SeekOrigin::END;
    }
    else
    {
      throw TypeError("Seek origin must be :start, :current, or :end.");
    }

    const auto position = open_stream(args[0]).seek(offset, origin);
    if (!position)
    {
      throw IOException("Binary read stream does not support seeking.");
    }
    return position_value(*position);
  }

  /** StreamSizeBangFunction - roo.io/stream-size! */
  FUNC_IMPL(StreamSizeBangFunction,
            SIG((FN_ARGS((&Type::ANY)),
                 EXEC_DISPATCH(&StreamSizeBangFunction::exec_stream_size))))

  EXEC_BODY(StreamSizeBangFunction, exec_stream_size)
  {
    const auto size = open_stream(args[0]).size();
    return size ? position_value(*size) : Constant::NIL;
  }

  /** CloseBangFunction - roo.io/close! */
  FUNC_IMPL(CloseBangFunction,
            SIG((FN_ARGS((&Type::ANY)), EXEC_DISPATCH(&CloseBangFunction::exec_close))))

  EXEC_BODY(CloseBangFunction, exec_close)
  {
    stream_handle(args[0]).stream.reset();
    return Constant::NIL;
  }
} // namespace Roo
