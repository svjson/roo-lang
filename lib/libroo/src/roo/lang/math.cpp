
#include <cmath>
#include <cstdint>
#include <limits>

#include <roo/exception.h>
#include <roo/lang/math.h>

namespace Roo
{
  namespace
  {
    sptr_val integral_number(std::int64_t value)
    {
      if (value >= std::numeric_limits<std::int32_t>::min() &&
          value <= std::numeric_limits<std::int32_t>::max())
      {
        return Value::number(static_cast<int>(value));
      }

      return Value::number(
        Value::Number{.num_type = Value::NumberType::LONG, .long_value = value});
    }

    sptr_val rounded_number(const Value::Number& num, double (*round_fn)(double))
    {
      switch (num.num_type)
      {
      case Value::NumberType::INT:
        return Value::number(num.int_value);
      case Value::NumberType::LONG:
        return integral_number(num.long_value);
      case Value::NumberType::FLOAT:
      case Value::NumberType::DOUBLE:
        break;
      }

      const double rounded = round_fn(num.get_double());
      if (!std::isfinite(rounded))
      {
        return Constant::NIL;
      }

      const long double min =
        static_cast<long double>(std::numeric_limits<std::int64_t>::min());
      const long double max =
        static_cast<long double>(std::numeric_limits<std::int64_t>::max());
      const long double candidate = static_cast<long double>(rounded);
      if (candidate < min || candidate > max)
      {
        return Constant::NIL;
      }

      return integral_number(static_cast<std::int64_t>(rounded));
    }
  } // namespace

  /** AbsFunction - roo/abs */
  FUNC_IMPL(AbsFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&AbsFunction::exec_abs))))

  EXEC_BODY(AbsFunction, exec_abs)
  {
    if (args[0]->type == Value::Type::NIL)
    {
      return Constant::NIL;
    }

    const auto& num = args[0]->num();
    switch (num.num_type)
    {
    case Value::NumberType::INT:
      if (num.int_value == std::numeric_limits<std::int32_t>::min())
        return Value::number(-static_cast<long long>(num.int_value));
      return Value::number(std::abs(num.int_value));
    case Value::NumberType::LONG:
      if (num.long_value == std::numeric_limits<std::int64_t>::min())
        return Value::number(-static_cast<double>(num.long_value));
      return Value::number(std::abs(num.long_value));
    case Value::NumberType::FLOAT:
      return Value::number(std::abs(num.float_value));
    case Value::NumberType::DOUBLE:
      return Value::number(std::abs(num.double_value));
    }
    throw TypeError("Invalid runtime number kind");
  }

  /** CeilFunction - roo/ceil */
  FUNC_IMPL(CeilFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&CeilFunction::exec_ceil))))

  EXEC_BODY(CeilFunction, exec_ceil)
  {
    if (args[0]->type == Value::Type::NIL)
    {
      return Constant::NIL;
    }

    const Value::Number& num = std::get<const Value::Number>(args[0]->value);
    return rounded_number(num, std::ceil);
  }

  /** FloorFunction - roo/floor */
  FUNC_IMPL(FloorFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&FloorFunction::exec_floor))))

  EXEC_BODY(FloorFunction, exec_floor)
  {
    if (args[0]->type == Value::Type::NIL)
    {
      return Constant::NIL;
    }

    const Value::Number& num = std::get<const Value::Number>(args[0]->value);
    return rounded_number(num, std::floor);
  }

  /** RoundFunction - roo/round */
  FUNC_IMPL(RoundFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&RoundFunction::exec_round))))

  EXEC_BODY(RoundFunction, exec_round)
  {
    if (args[0]->type == Value::Type::NIL)
    {
      return Constant::NIL;
    }

    const Value::Number& num = std::get<const Value::Number>(args[0]->value);
    return rounded_number(num, std::round);
  }

  /** PowFunction - roo/pow */
  FUNC_IMPL(PowFunction,
            SIG((FN_ARGS((&Type::NUMBER), (&Type::NUMBER)),
                 EXEC_DISPATCH(&PowFunction::exec_pow))))

  EXEC_BODY(PowFunction, exec_pow)
  {
    if (args[0]->type == Value::Type::NIL || args[1]->type == Value::Type::NIL)
    {
      return Constant::NIL;
    }

    const auto& base = std::get<const Value::Number>(args[0]->value);
    const auto& exponent = std::get<const Value::Number>(args[1]->value);
    if (base.num_type != Value::NumberType::DOUBLE &&
        exponent.num_type != Value::NumberType::DOUBLE &&
        (base.num_type == Value::NumberType::FLOAT ||
         exponent.num_type == Value::NumberType::FLOAT))
      return Value::number(std::pow(base.get_float(), exponent.get_float()));
    return Value::number(std::pow(base.get_double(), exponent.get_double()));
  }

  /** SqrtFunction - roo/sqrt */
  FUNC_IMPL(SqrtFunction,
            SIG((FN_ARGS((&Type::NUMBER)), EXEC_DISPATCH(&SqrtFunction::exec_sqrt))))

  EXEC_BODY(SqrtFunction, exec_sqrt)
  {
    const auto& num = args[0]->num();
    if (num.num_type == Value::NumberType::FLOAT)
      return Value::number(std::sqrt(num.float_value));
    return Value::number(std::sqrt(num.get_double()));
  }

} // namespace Roo
