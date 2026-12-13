#include <cstdint>
#include <limits>

#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using ModulusFunction = RooTest::RuntimeTestFixture;

TEST_F(ModulusFunction, integer_result_has_divisor_sign)
{
  EXPECT_EQ(runtime.eval("(mod 5 3)")->i64(), 2);
  EXPECT_EQ(runtime.eval("(mod -5 3)")->i64(), 1);
  EXPECT_EQ(runtime.eval("(mod 5 -3)")->i64(), -1);
  EXPECT_EQ(runtime.eval("(mod -5 -3)")->i64(), -2);
  EXPECT_EQ(runtime.eval("(mod -6 3)")->i64(), 0);
  EXPECT_EQ(runtime.eval("(mod 6 -3)")->i64(), 0);
}

TEST_F(ModulusFunction, double_operands_produce_double_results)
{
  runtime.get_current_namespace().store("dividend", Roo::Value::number(-5.5));
  runtime.get_current_namespace().store("divisor", Roo::Value::number(-2.0));
  runtime.get_current_namespace().store("multiple", Roo::Value::number(6.0));
  auto fractional_dividend = runtime.eval("(mod dividend 2)");
  auto fractional_divisor = runtime.eval("(mod 5 divisor)");
  auto exact_multiple = runtime.eval("(mod multiple -3)");

  EXPECT_EQ(fractional_dividend->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(fractional_dividend->num().get_double(), 0.5);
  EXPECT_EQ(fractional_divisor->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(fractional_divisor->num().get_double(), -1.0);
  EXPECT_EQ(exact_multiple->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(exact_multiple->num().get_double(), 0.0);
}

TEST_F(ModulusFunction, single_precision_operands_produce_single_precision_results)
{
  const auto single = runtime.eval("(mod (float -5.5) 2)");
  EXPECT_EQ(single->num().num_type, Roo::Value::NumberType::FLOAT);
  EXPECT_EQ(single->f32(), 0.5f);
  const auto rounded = runtime.eval("(mod (float -0.00000001) (float 2.5))");
  EXPECT_EQ(rounded->num().num_type, Roo::Value::NumberType::FLOAT);
  EXPECT_LT(rounded->f32(), 2.5f);
  EXPECT_GE(rounded->f32(), 0.0f);
}

TEST_F(ModulusFunction, floating_rounding_keeps_result_below_divisor)
{
  runtime.get_current_namespace().store("tiny", Roo::Value::number(-1.0e-16));
  const double result = runtime.eval("(mod tiny 2.5)")->num().get_double();
  EXPECT_GT(result, 0.0);
  EXPECT_LT(result, 2.5);
}

TEST_F(ModulusFunction, zero_divisor_raises_catchable_arithmetic_error)
{
  EXPECT_THROW(runtime.eval("(mod 5 0)"), Roo::ArithmeticError);
  EXPECT_THROW(runtime.eval("(mod 5 0.0)"), Roo::ArithmeticError);
  EXPECT_EQ(runtime
              .eval("(guard ((:roo/arithmetic-error [e] (:type e)))"
                    " (mod 5 0))")
              ->str(),
            "roo/arithmetic-error");
}

TEST_F(ModulusFunction, nil_arguments_raise_type_error)
{
  EXPECT_THROW(runtime.eval("(mod nil 2)"), Roo::TypeError);
  EXPECT_THROW(runtime.eval("(mod 2 nil)"), Roo::TypeError);
}

TEST_F(ModulusFunction, integer_extremes_do_not_overflow)
{
  const auto minimum = std::numeric_limits<std::int64_t>::min();
  EXPECT_EQ(runtime.eval("(mod -9223372036854775808 -1)")->i64(), 0);
  EXPECT_EQ(runtime.eval("(mod -9223372036854775808 3)")->i64(), 1);
  const auto result = runtime.eval("(mod 1 -9223372036854775808)");
  ASSERT_EQ(result->num().num_type, Roo::Value::NumberType::LONG);
  EXPECT_EQ(result->num().long_value, minimum + 1);
}
