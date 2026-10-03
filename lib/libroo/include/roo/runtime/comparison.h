#ifndef ROO__RUNTIME__COMPARISON_H
#define ROO__RUNTIME__COMPARISON_H

#include <roo/export.h>
#include <roo/runtime/value.h>

namespace Roo
{
  /**
   * @brief Compare values recursively with floating-point tolerance.
   *
   * Floating-point comparisons allow a difference of sqrt(double epsilon)
   * times max(1, abs(left), abs(right)). If either operand stores a float,
   * the tolerance is at least float epsilon times max(abs(left), abs(right))
   * to account for its rounding precision. Two integral numbers compare exactly.
   * NaN never compares equal; infinities compare equal only to themselves.
   *
   * Lists, vectors, and maps retain their types, sizes, and element order.
   * Map keys compare exactly, while values compare recursively. Other types,
   * including native objects, use their existing equality contract.
   *
   * @param left Left operand.
   * @param right Right operand.
   * @return True if the operands match under these comparison rules.
   * @since 0.1.0
   */
  ROO_API bool approx_equal(const Value& left, const Value& right);
} // namespace Roo

#endif
