#ifndef ROO__LANG__MATH__MATH_NAMESPACE_H
#define ROO__LANG__MATH__MATH_NAMESPACE_H

#include <roo/namespace.h>

namespace Roo
{
  /*!
   * @brief Create the immutable native roo.math namespace.
   *
   * The namespace contains trigonometric functions operating on radians.
   */
  Namespace make_math_namespace();
} // namespace Roo

#endif
