#include "runtime_fixture.h"
#include <gtest/gtest.h>

using SqrtFunction = RooTest::RuntimeTestFixture;

TEST_F(SqrtFunction, preserves_floating_precision)
{
  const auto single = runtime.eval("(sqrt (float 4))");
  EXPECT_EQ(single->num().num_type, Roo::Value::NumberType::FLOAT);
  EXPECT_EQ(single->f32(), 2.0f);
  const auto wide = runtime.eval("(sqrt 1.0000000002)");
  EXPECT_EQ(wide->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(wide->f64(), 1.0000000001);
}
