#include "roo/lang/math/math_namespace.h"

#include <map>
#include <numbers>
#include <string>

#include <roo/lang/math/angle.h>
#include <roo/lang/math/trig.h>
#include <roo/runtime/value.h>

namespace Roo
{
  Namespace make_math_namespace()
  {
    std::map<std::string, sptr_val> symbols;
    symbols.emplace("PI", Value::number(std::numbers::pi));
    symbols.emplace("acos", AcosFunction::make());
    symbols.emplace("asin", AsinFunction::make());
    symbols.emplace("atan", AtanFunction::make());
    symbols.emplace("atan2", Atan2Function::make());
    symbols.emplace("cos", CosFunction::make());
    symbols.emplace("cosh", CoshFunction::make());
    symbols.emplace("degrees->radians", DegreesToRadiansFunction::make());
    symbols.emplace("radians->degrees", RadiansToDegreesFunction::make());
    symbols.emplace("sin", SinFunction::make());
    symbols.emplace("sinh", SinhFunction::make());
    symbols.emplace("tan", TanFunction::make());
    symbols.emplace("tanh", TanhFunction::make());

    return Namespace::make_lang("roo.math", std::move(symbols));
  }
} // namespace Roo
