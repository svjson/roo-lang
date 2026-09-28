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
   * The calculation uses double-precision floating-point arithmetic. Integer
   * angles are converted to double precision before evaluation.
   *
   * Usage:
   * @code
   * (roo.math/cos 0) => 1
   * (roo.math/cos 0.5) ; approximately 0.8775825618903728
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | angle | Angle in radians.                                                  |
   *
   * @return A number, using double precision for nonintegral results.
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
   * The calculation uses double-precision floating-point arithmetic. Integer
   * angles are converted to double precision before evaluation.
   *
   * Usage:
   * @code
   * (roo.math/sin 0) => 0
   * (roo.math/sin 0.5) ; approximately 0.479425538604203
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | angle | Angle in radians.                                                  |
   *
   * @return A number, using double precision for nonintegral results.
   */
  FUNC(SinFunction, sin);
} // namespace Roo

#endif
