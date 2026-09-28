#include "roo/lang/math/trig.h"

#include <cmath>

namespace Roo
{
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
} // namespace Roo
