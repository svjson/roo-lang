#include "roo/lang/math/trig.h"

#include <cmath>

namespace Roo
{
  /** AcosFunction - roo.math/acos */
  FUNC_IMPL(AcosFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&AcosFunction::exec_acos))))

  EXEC_BODY(AcosFunction, exec_acos)
  {
    return Value::number(std::acos(args[0]->f64()));
  }

  /** AsinFunction - roo.math/asin */
  FUNC_IMPL(AsinFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&AsinFunction::exec_asin))))

  EXEC_BODY(AsinFunction, exec_asin)
  {
    return Value::number(std::asin(args[0]->f64()));
  }

  /** AtanFunction - roo.math/atan */
  FUNC_IMPL(AtanFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&AtanFunction::exec_atan))))

  EXEC_BODY(AtanFunction, exec_atan)
  {
    return Value::number(std::atan(args[0]->f64()));
  }

  /** Atan2Function - roo.math/atan2 */
  FUNC_IMPL(Atan2Function,
            SIG((FN_ARGS((&Type::NUMBER), (&Type::NUMBER)),
                 EXEC_DISPATCH(&Atan2Function::exec_atan2))))

  EXEC_BODY(Atan2Function, exec_atan2)
  {
    return Value::number(std::atan2(args[0]->f64(), args[1]->f64()));
  }

  /** CosFunction - roo.math/cos */
  FUNC_IMPL(CosFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&CosFunction::exec_cos))))

  EXEC_BODY(CosFunction, exec_cos)
  {
    return Value::number(
      std::cos(std::get<const Value::Number>(args[0]->value).get_double()));
  }

  /** SinFunction - roo.math/sin */
  FUNC_IMPL(SinFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&SinFunction::exec_sin))))

  EXEC_BODY(SinFunction, exec_sin)
  {
    return Value::number(
      std::sin(std::get<const Value::Number>(args[0]->value).get_double()));
  }

  /** TanFunction - roo.math/tan */
  FUNC_IMPL(TanFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&TanFunction::exec_tan))))

  EXEC_BODY(TanFunction, exec_tan)
  {
    return Value::number(std::tan(args[0]->f64()));
  }
} // namespace Roo
