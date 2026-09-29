#include "roo/lang/math/angle.h"

#include <numbers>

namespace Roo
{
  /** DegreesToRadiansFunction - roo.math/degrees->radians */
  FUNC_IMPL(DegreesToRadiansFunction,
            SIG((FN_ARGS((&Type::NUMBER)),
                 EXEC_DISPATCH(&DegreesToRadiansFunction::exec_degrees_to_radians))))

  EXEC_BODY(DegreesToRadiansFunction, exec_degrees_to_radians)
  {
    return Value::number(args[0]->f64() * (std::numbers::pi / 180.0));
  }

  /** RadiansToDegreesFunction - roo.math/radians->degrees */
  FUNC_IMPL(RadiansToDegreesFunction,
            SIG((FN_ARGS((&Type::NUMBER)),
                 EXEC_DISPATCH(&RadiansToDegreesFunction::exec_radians_to_degrees))))

  EXEC_BODY(RadiansToDegreesFunction, exec_radians_to_degrees)
  {
    return Value::number(args[0]->f64() * (180.0 / std::numbers::pi));
  }
} // namespace Roo
