#include "runtime_fixture.h"
#include <gtest/gtest.h>

using PowFunction = RooTest::RuntimeTestFixture;

TEST_F(PowFunction, raises_base_to_exponent)
{
  EXPECT_EQ(*runtime.eval("(pow 2 3)"), *Roo::Value::number(8.0f));
  EXPECT_EQ(*runtime.eval("(pow 5 0)"), *Roo::Value::number(1.0f));
  EXPECT_EQ(*runtime.eval("(pow 9 0.5)"), *Roo::Value::number(3.0f));
}

TEST_F(PowFunction, nil_returns_nil)
{
  EXPECT_EQ(*runtime.eval("(pow nil 2)"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval("(pow 2 nil)"), *Roo::Constant::NIL);
}

TEST_F(PowFunction, preserves_floating_precision)
{
  EXPECT_EQ(runtime.eval("(pow (float 2) (float 3))")->num().num_type,
            Roo::Value::NumberType::FLOAT);
  EXPECT_EQ(runtime.eval("(pow (float 2) 3)")->num().num_type,
            Roo::Value::NumberType::FLOAT);
  const auto wide = runtime.eval("(pow 1.0000000001 1)");
  EXPECT_EQ(wide->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(wide->f64(), 1.0000000001);
}
