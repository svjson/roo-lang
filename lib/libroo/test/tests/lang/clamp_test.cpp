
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

TEST_F(ClampFunction, clamp_uses_fixed_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 5 10 0)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp -1 0 10)"), *Roo::Value::number(0));
  EXPECT_EQ(*runtime.eval("(clamp 11 0 10)"), *Roo::Value::number(10));
}

TEST_F(ClampFunction, clamp_allows_nil_bounds)
{
  EXPECT_EQ(*runtime.eval("(clamp 12 nil nil)"), *Roo::Value::number(12));
  EXPECT_EQ(*runtime.eval("(clamp 12 nil 10)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 12 10 nil)"), *Roo::Value::number(12));
  EXPECT_EQ(*runtime.eval("(clamp 8 10 nil)"), *Roo::Value::number(10));
  EXPECT_EQ(*runtime.eval("(clamp 8 nil 10)"), *Roo::Value::number(8));
  EXPECT_EQ(*runtime.eval("(clamp nil nil nil)"), *Roo::Constant::NIL);
}

TEST_F(ClampFunction, compares_at_double_precision)
{
  const auto result = runtime.eval("(clamp 1.0000000002 0 1.0000000001)");
  EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(result->f64(), 1.0000000001);
}
