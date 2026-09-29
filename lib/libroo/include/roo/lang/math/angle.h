#ifndef ROO__LANG__MATH__ANGLE_H
#define ROO__LANG__MATH__ANGLE_H

#include <roo/exec.h>

namespace Roo
{
  /*!
   * @brief Convert an angle from degrees to radians.
   * @since 0.1.0
   * @see roo.math/radians->degrees
   *
   * Multiplies the angle by PI / 180 using double-precision arithmetic.
   * Negative angles and angles beyond a full turn are preserved without
   * normalization. Integer and single-precision inputs are converted to
   * double precision before calculation.
   *
   * Usage:
   * @code
   * (roo.math/degrees->radians 180) ; roo.math/PI
   * (roo.math/degrees->radians -90) ; approximately -1.5707963267948966
   * @endcode
   *
   * | Arg   | Description       |
   * | ----- | ----------------- |
   * | angle | Angle in degrees. |
   *
   * @return A DOUBLE number containing the angle in radians.
   */
  FUNC(DegreesToRadiansFunction, degrees_to_radians);

  /*!
   * @brief Convert an angle from radians to degrees.
   * @since 0.1.0
   * @see roo.math/degrees->radians
   *
   * Multiplies the angle by 180 / PI using double-precision arithmetic.
   * Negative angles and angles beyond a full turn are preserved without
   * normalization. Integer and single-precision inputs are converted to
   * double precision before calculation.
   *
   * Usage:
   * @code
   * (roo.math/radians->degrees roo.math/PI) => 180
   * (roo.math/radians->degrees (/ roo.math/PI 2)) => 90
   * @endcode
   *
   * | Arg   | Description       |
   * | ----- | ----------------- |
   * | angle | Angle in radians. |
   *
   * @return A DOUBLE number containing the angle in degrees.
   */
  FUNC(RadiansToDegreesFunction, radians_to_degrees);
} // namespace Roo

#endif
