#ifndef ROO__LANG__MATH__MATH_NAMESPACE_H
#define ROO__LANG__MATH__MATH_NAMESPACE_H

#include <roo/namespace.h>

namespace Roo
{
  /*!
   * @brief Create the immutable native roo.math namespace.
   * @since 0.1.0
   *
   * The namespace contains trigonometric functions operating on radians,
   * hyperbolic functions, and degree/radian conversion functions. `roo.math/PI` is the
   * constant for the ratio of a circle's circumference to its diameter,
   * approximately 3.141592653589793.
   *
   * @return An immutable namespace containing the mathematical symbols.
   */
  Namespace make_math_namespace();
} // namespace Roo

#endif
