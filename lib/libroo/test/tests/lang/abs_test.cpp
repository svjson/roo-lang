#include "runtime_fixture.h"
#include <gtest/gtest.h>

using AbsFunction = RooTest::RuntimeTestFixture;

TEST_F(AbsFunction, absolute_value)
{
  EXPECT_EQ(*runtime.eval("(abs -10)"), *Roo::Value::number(10.0f));
  EXPECT_EQ(*runtime.eval("(abs 10)"), *Roo::Value::number(10.0f));
}

TEST_F(AbsFunction, nil_returns_nil)
{
  EXPECT_EQ(*runtime.eval("(abs nil)"), *Roo::Constant::NIL);
}

TEST_F(AbsFunction, preserves_numeric_kinds_and_precision)
{
  EXPECT_EQ(runtime.eval("(abs (float -1.25))")->num().num_type,
            Roo::Value::NumberType::FLOAT);
  const auto wide = runtime.eval("(abs -1.0000000001)");
  EXPECT_EQ(wide->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(wide->f64(), 1.0000000001);
  EXPECT_EQ(runtime.eval("(abs -9007199254740993)")->num().long_value, 9007199254740993LL);
}
