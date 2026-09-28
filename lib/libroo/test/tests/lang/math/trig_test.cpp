#include "runtime_fixture.h"
#include <gtest/gtest.h>

using SinFunction = RooTest::RuntimeTestFixture;
using CosFunction = RooTest::RuntimeTestFixture;

TEST_F(SinFunction, accepts_integer_and_floating_point_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/sin 0)")->f64(), 0.0);
  EXPECT_NEAR(runtime.eval("(roo.math/sin 1)")->f64(), 0.8414709848078965, 1e-7);
  EXPECT_NEAR(runtime.eval("(roo.math/sin 1.5707963267948966)")->f64(), 1.0, 1e-7);
  EXPECT_NEAR(runtime.eval("(roo.math/sin -1.5707963267948966)")->f64(), -1.0, 1e-7);
}

TEST_F(CosFunction, accepts_integer_and_floating_point_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/cos 0)")->f64(), 1.0);
  EXPECT_NEAR(runtime.eval("(roo.math/cos 1)")->f64(), 0.5403023058681398, 1e-7);
  EXPECT_NEAR(runtime.eval("(roo.math/cos 1.5707963267948966)")->f64(), 0.0, 1e-7);
  EXPECT_NEAR(runtime.eval("(roo.math/cos -3.141592653589793)")->f64(), -1.0, 1e-7);
}
