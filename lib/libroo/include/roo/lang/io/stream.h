#ifndef ROO__LANG__IO__STREAM_H
#define ROO__LANG__IO__STREAM_H

#include <roo/exec.h>

namespace Roo
{
  /*!
   * @brief Open a binary read stream from the configured filesystem.
   *
   * The returned stream owns its input and may be closed explicitly with
   * close! or released when no Roo value refers to it.
   *
   * Usage:
   * @code
   * (roo.io/open-read! "assets/image.png") => <read stream>
   * @endcode
   *
   * | Arg  | Description             |
   * | ---- | ----------------------- |
   * | path | The file path to open.  |
   *
   * @return An opaque binary read stream.
   */
  FUNC(OpenReadBangFunction, open_read)

  /*!
   * @brief Read up to count bytes from a binary read stream.
   *
   * A short read still contains data. Continue reading until this function
   * returns nil; an empty vector is never returned. Count must be positive.
   *
   * Usage:
   * @code
   * (roo.io/read-bytes! stream 1024) => [0 255 42]
   * (roo.io/read-bytes! stream 1024) => nil
   * @endcode
   *
   * | Arg    | Description                    |
   * | ------ | ------------------------------ |
   * | stream | An open binary read stream.    |
   * | count  | A positive integer byte count. |
   *
   * @return A vector of byte integers from 0 to 255, or nil at end of input.
   */
  FUNC(ReadBytesBangFunction, read_bytes)

  /*!
   * @brief Seek to a byte position in a binary read stream.
   *
   * Seeking raises an I/O error when the stream does not support it.
   *
   * Usage:
   * @code
   * (roo.io/seek! stream 0 :start) => 0
   * @endcode
   *
   * | Arg    | Description                            |
   * | ------ | -------------------------------------- |
   * | stream | An open binary read stream.            |
   * | offset | A signed byte offset.                  |
   * | origin | One of :start, :current, and :end.     |
   *
   * @return The new byte position.
   */
  FUNC(SeekBangFunction, seek)

  /*!
   * @brief Get the size of a binary read stream when available.
   *
   * Usage:
   * @code
   * (roo.io/stream-size! stream) => 4096
   * @endcode
   *
   * | Arg    | Description                 |
   * | ------ | --------------------------- |
   * | stream | An open binary read stream. |
   *
   * @return The byte count, or nil when unknown.
   */
  FUNC(StreamSizeBangFunction, stream_size)

  /*!
   * @brief Close a binary read stream.
   *
   * All aliases share the closed state. Closing again has no effect.
   *
   * Usage:
   * @code
   * (roo.io/close! stream) => nil
   * @endcode
   *
   * | Arg    | Description           |
   * | ------ | --------------------- |
   * | stream | A binary read stream. |
   *
   * @return nil.
   */
  FUNC(CloseBangFunction, close)
} // namespace Roo

#endif
