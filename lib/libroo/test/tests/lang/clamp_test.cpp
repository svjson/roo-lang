
#include "runtime_fixture.h"
#include <gtest/gtest.h>

using ClampFunction = RooTest::RuntimeTestFixture;

TEST_F(ClampFunction, returns_value_when_within_range)
{
  EXPECT_EQ(*runtime.eval("(clamp 5 0 10)"), *Roo::Value::number(5));
  EXPECT_EQ(*runtime.eval("(clamp 0 0 10)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 10 0 10)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 0 -5 5)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 0.5 0 1)"), *Roo::Value::number(0.5f));
}

TEST_F(ClampFunction, clamps_to_low_when_below_range)
{
  EXPECT_EQ(*runtime.eval("(clamp -1 0 10)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp -99 0 10)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 1 3 7)"), *Roo::Value::number(3));
}

TEST_F(ClampFunction, clamps_to_high_when_above_range)
{
  EXPECT_EQ(*runtime.eval("(clamp 11 0 10)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 99 0 10)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 9 3 7)"), *Roo::Value::number(7));
}

TEST_F(ClampFunction, accepts_reversed_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 5 10 0)"), *Roo::Value::number(5));
  EXPECT_EQ(*runtime.eval("(clamp -1 10 0)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 11 10 0)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 0 10 0)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 10 10 0)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp -5 -1 -10)"), *Roo::Value::number(-5));
}

TEST_F(ClampFunction, clamps_to_larger_of_reversed_fractional_bounds)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(clamp 2 1 (/ 1 3))")->f64(), 1.0);
}

TEST_F(ClampFunction, clamps_to_larger_of_reversed_integer_bounds)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(clamp 12 10 2)")->f64(), 10.0);
}

TEST_F(ClampFunction, accepts_reversed_fractional_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 0.5 0.75 0.25)"), *runtime.eval("0.5"));
  EXPECT_EQ(*runtime.eval("(clamp 0 0.75 0.25)"), *runtime.eval("0.25"));
  EXPECT_EQ(*runtime.eval("(clamp 1 0.75 0.25)"), *runtime.eval("0.75"));
}

TEST_F(ClampFunction, accepts_equal_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 0 0.5 0.5)"), *runtime.eval("0.5"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5 0.5 0.5)"), *runtime.eval("0.5"));
  EXPECT_EQ(*runtime.eval("(clamp 1 0.5 0.5)"), *runtime.eval("0.5"));
}

TEST_F(ClampFunction, clamp_allows_nil_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 12 nil nil)"), *Roo::Value::number(12));
  EXPECT_EQ(*runtime.eval("(clamp 12 nil 10)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 12 10 nil)"), *Roo::Value::number(12));
  EXPECT_EQ(*runtime.eval("(clamp 8 10 nil)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 8 nil 10)"), *Roo::Value::number(8));
  EXPECT_EQ(*runtime.eval("(clamp 5 nil 0)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 5 10 nil)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp nil nil nil)"), *Roo::Constant::NIL);
}

TEST_F(ClampFunction, returns_nil_for_nil_input)
{
  EXPECT_EQ(*runtime.eval("(clamp nil 0 10)"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval("(clamp nil 10 0)"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval("(clamp nil nil 10)"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval("(clamp nil 10 nil)"), *Roo::Constant::NIL);
}

TEST_F(ClampFunction, compares_at_double_precision)
{
  const auto result = runtime.eval("(clamp 1.0000000002 0 1.0000000001)");
  EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(result->f64(), 1.0000000001);
}

TEST_F(ClampFunction, preserves_values_within_fractional_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 0 0 0.75)"), *runtime.eval("0"));
  EXPECT_EQ(*runtime.eval("(clamp 0.25 0.25 0.75)"), *runtime.eval("0.25"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5 0.25 0.75)"), *runtime.eval("0.5"));
  EXPECT_EQ(*runtime.eval("(clamp 0.75 0.25 0.75)"), *runtime.eval("0.75"));
  EXPECT_EQ(*runtime.eval("(clamp 0.3 0.1 0.9)"), *runtime.eval("0.3"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5 nil 0.75)"), *runtime.eval("0.5"));
}

TEST_F(ClampFunction, clamps_to_fractional_upper_bound)
{
  EXPECT_EQ(*runtime.eval("(clamp 1 0 0.75)"), *runtime.eval("0.75"));
  EXPECT_EQ(*runtime.eval("(clamp 0.875 0.25 0.75)"), *runtime.eval("0.75"));
  EXPECT_EQ(*runtime.eval("(clamp 0.9 0.1 0.8)"), *runtime.eval("0.8"));
  EXPECT_EQ(*runtime.eval("(clamp 1 nil 0.75)"), *runtime.eval("0.75"));
}

TEST_F(ClampFunction, clamps_to_fractional_lower_bound)
{
  EXPECT_EQ(*runtime.eval("(clamp 0 0.25 0.75)"), *runtime.eval("0.25"));
  EXPECT_EQ(*runtime.eval("(clamp 0.125 0.25 0.75)"), *runtime.eval("0.25"));
  EXPECT_EQ(*runtime.eval("(clamp 0.1 0.2 0.8)"), *runtime.eval("0.2"));
}

TEST_F(ClampFunction, preserves_precision_with_fractional_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 0.5000000001 0 0.5000000002)"),
            *runtime.eval("0.5000000001"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5000000002 0 0.5000000001)"),
            *runtime.eval("0.5000000001"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5000000001 0.5000000002 0.75)"),
            *runtime.eval("0.5000000002"));
}

TEST_F(ClampFunction, preserves_precision_with_reversed_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 0.5000000002 0.5000000003 0.5000000001)"),
            *runtime.eval("0.5000000002"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5 0.5000000003 0.5000000001)"),
            *runtime.eval("0.5000000001"));
  EXPECT_EQ(*runtime.eval("(clamp 0.5000000004 0.5000000003 0.5000000001)"),
            *runtime.eval("0.5000000003"));
}
