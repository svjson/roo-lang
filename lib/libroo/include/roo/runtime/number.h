#ifndef ROO__RUNTIME__NUMBER_H
#define ROO__RUNTIME__NUMBER_H

#include <string_view>

#include <roo/runtime/value.h>

namespace Roo
{
  /**
   * @brief Check whether a parsed float preserves its source decimal text.
   *
   * Compares the float's shortest decimal representation with the source
   * digits and scale, without first rounding the source through double.
   * Redundant zeros, a leading sign, surrounding whitespace, and decimal
   * exponent notation do not affect the comparison.
   *
   * @param number Float parsed directly from text.
   * @param text Fully validated numeric text. Non-decimal text does not match.
   * @return True if the decimal value is preserved at float precision.
   * @since 0.1.0
   */
  ROO_API bool decimal_fits_float(float number, std::string_view text);

  sptr_val convert_to_int(const sptr_val& value);
  sptr_val convert_to_float(const sptr_val& value);
  sptr_val convert_to_number(const sptr_val& value);
  bool is_digit(const Value& value);
} // namespace Roo

#endif /* ROO__RUNTIME__NUMBER_H */
