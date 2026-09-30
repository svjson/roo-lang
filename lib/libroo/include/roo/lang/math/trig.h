#ifndef ROO__LANG__MATH__TRIG_H
#define ROO__LANG__MATH__TRIG_H

#include <roo/exec.h>

namespace Roo
{
  /*!
   * @brief Return the inverse cosine of a number.
   * @since 0.1.0
   *
   * Computes the principal angle whose cosine is `number`. Inputs outside
   * the interval [-1, 1] have no real inverse cosine and produce NaN
   * (not a number). Inputs are not clamped to this interval.
   *
   * Usage:
   * @code
   * (roo.math/acos 1) => 0
   * (roo.math/acos 0) ; approximately 1.5707963267948966
   * @endcode
   *
   * | Arg    | Description                                     |
   * | ------ | ----------------------------------------------- |
   * | number | Cosine of the angle to recover, from -1 to 1.    |
   *
   * @return The inverse cosine of `number`, in radians between 0 and PI,
   * inclusive, or NaN if the input is outside [-1, 1] or is itself NaN.
   */
  FUNC(AcosFunction, acos);

  /*!
   * @brief Return the inverse sine of a number.
   * @since 0.1.0
   *
   * Computes the principal angle whose sine is `number`, preserving the
   * sign of zero. Inputs outside the interval [-1, 1] have no real inverse
   * sine and produce NaN (not a number). Inputs are not clamped to this interval.
   *
   * Usage:
   * @code
   * (roo.math/asin 0) => 0
   * (roo.math/asin 0.5) ; approximately 0.5235987755982989
   * @endcode
   *
   * | Arg    | Description                                     |
   * | ------ | ----------------------------------------------- |
   * | number | Sine of the angle to recover, from -1 to 1.      |
   *
   * @return The inverse sine of `number`, in radians between -PI/2 and PI/2,
   * inclusive, or NaN if the input is outside [-1, 1] or is itself NaN.
   */
  FUNC(AsinFunction, asin);

  /*!
   * @brief Return the inverse tangent of a number.
   * @since 0.1.0
   *
   * Computes the principal angle whose tangent is `number`. The result is in
   * radians between -PI/2 and PI/2, inclusive; infinite inputs give the endpoints.
   * The sign of zero is preserved.
   *
   * Usage:
   * @code
   * (roo.math/atan 0) => 0
   * (roo.math/atan 1) ; approximately 0.7853981633974483
   * @endcode
   *
   * | Arg    | Description                         |
   * | ------ | ----------------------------------- |
   * | number | Tangent of the angle to recover.    |
   *
   * @return The inverse tangent of `number`, in radians between -PI/2 and
   * PI/2, inclusive.
   */
  FUNC(AtanFunction, atan);

  /*!
   * @brief Return the angle from the positive horizontal axis to a point.
   * @since 0.1.0
   *
   * Computes the angle of the point `(x, y)` in radians, using both signs to
   * select the quadrant. Arguments are ordered `y`, then `x`. The result is
   * between -PI and PI, inclusive, with positive angles counterclockwise.
   * Unlike computing atan of y/x, this accepts a zero horizontal coordinate
   * and avoids overflow or underflow from dividing the coordinates.
   *
   * Signed zero selects the side of the horizontal axis: negative y zero
   * gives a negative angle. When both coordinates are zero, positive x zero
   * gives signed zero and negative x zero gives signed PI, with the sign
   * taken from y.
   *
   * Usage:
   * @code
   * (roo.math/atan2 1 0) ; approximately 1.5707963267948966
   * (roo.math/atan2 1 -1) ; approximately 2.356194490192345
   * @endcode
   *
   * | Arg | Description             |
   * | --- | ----------------------- |
   * | y   | Vertical coordinate.    |
   * | x   | Horizontal coordinate.  |
   *
   * @return The angle to `(x, y)`, in radians between -PI and PI, inclusive.
   */
  FUNC(Atan2Function, atan2);

  /*!
   * @brief Return the cosine of an angle.
   * @since 0.1.0
   *
   * Computes the horizontal coordinate on the unit circle at `angle` radians.
   * Zero radians points along the positive horizontal axis; increasing angles
   * turn counterclockwise.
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
   * @return The cosine of `angle`, between -1 and 1, inclusive.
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
   * @return The sine of `angle`, between -1 and 1, inclusive.
   */
  FUNC(SinFunction, sin);

  /*!
   * @brief Return the tangent of an angle.
   * @since 0.1.0
   *
   * Computes the ratio of sine to cosine at `angle` radians. The tangent
   * is periodic with period PI and preserves the sign of zero. Near odd
   * multiples of PI/2, small changes in the angle can produce
   * very large changes in the result; floating-point approximations of these
   * angles do not represent exact poles.
   *
   * Usage:
   * @code
   * (roo.math/tan 0) => 0
   * (roo.math/tan 0.5) ; approximately 0.5463024898437905
   * @endcode
   *
   * | Arg   | Description        |
   * | ----- | ------------------ |
   * | angle | Angle in radians.  |
   *
   * @return The tangent of `angle`.
   */
  FUNC(TanFunction, tan);
} // namespace Roo

#endif
