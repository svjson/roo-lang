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
   * Multiplies the angle by PI / 180.
   * Negative angles and angles beyond a full turn are preserved without
   * normalization.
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
   * @return The equivalent angle in radians, without wrapping to a single turn.
   */
  FUNC(DegreesToRadiansFunction, degrees_to_radians);

  /*!
   * @brief Convert an angle from radians to degrees.
   * @since 0.1.0
   * @see roo.math/degrees->radians
   *
   * Multiplies the angle by 180 / PI.
   * Negative angles and angles beyond a full turn are preserved without
   * normalization.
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
   * @return The equivalent angle in degrees, without wrapping to a single turn.
   */
  FUNC(RadiansToDegreesFunction, radians_to_degrees);
} // namespace Roo

#endif
