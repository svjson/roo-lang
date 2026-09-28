#include "roo/lang/math/math_namespace.h"

#include <map>
#include <string>

#include <roo/lang/math/trig.h>
#include <roo/runtime/value.h>

namespace Roo
{
  Namespace make_math_namespace()
  {
    std::map<std::string, sptr_val> symbols;
    symbols.emplace("cos", CosFunction::make());
    symbols.emplace("sin", SinFunction::make());

    return Namespace::make_lang("roo.math", std::move(symbols));
  }
} // namespace Roo
