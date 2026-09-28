#ifndef ROO__LANG__MATH__TRIG_H
#define ROO__LANG__MATH__TRIG_H

#include <roo/exec.h>

namespace Roo
{
  /*!
   * @brief Return the cosine of an angle.
   * @since 0.1.0
   *
   * Computes the horizontal coordinate on the unit circle at `angle` radians.
   * Zero radians points along the positive horizontal axis; increasing angles
   * turn counterclockwise.
   *
   * The calculation uses single-precision floating-point arithmetic, so results
   * are approximate even when the input is stored with greater precision.
   *
   * Usage:
   * @code
   * (roo.math/cos 0) => 1.0
   * (roo.math/cos 3.141592653589793) => -1.0
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | angle | Angle in radians.                                                  |
   *
   * @return A floating-point number.
   */
  FUNC(CosFunction, cos);

  /*!
   * @brief Return the sine of an angle.
   * @since 0.1.0
   *
   * Computes the vertical coordinate on the unit circle at `angle` radians.
   * Zero radians points along the positive horizontal axis; increasing angles
   * turn counterclockwise.
   *
   * The calculation uses single-precision floating-point arithmetic, so results
   * are approximate even when the input is stored with greater precision.
   *
   * Usage:
   * @code
   * (roo.math/sin 0) => 0.0
   * (roo.math/sin 1.5707963267948966) => 1.0
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | angle | Angle in radians.                                                  |
   *
   * @return A floating-point number.
   */
  FUNC(SinFunction, sin);
} // namespace Roo

#endif
