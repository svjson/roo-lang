#include "runtime_fixture.h"
#include <gtest/gtest.h>

using SinFunction = RooTest::RuntimeTestFixture;
using CosFunction = RooTest::RuntimeTestFixture;

TEST_F(SinFunction, accepts_integer_and_floating_point_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/sin 0)")->f64(), 0.0);
  EXPECT_NEAR(runtime.eval("(roo.math/sin 1)")->f64(), 0.8414709848078965, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sin 0.5)")->f64(), 0.479425538604203, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sin -0.5)")->f64(), -0.479425538604203, 1e-15);
}

TEST_F(SinFunction, preserves_runtime_floating_point_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/sin (/ 10000000001 10000000000))")->f64(),
              0.8414709848619267,
              1e-15);
}

TEST_F(SinFunction, preserves_large_integer_angles)
{
  EXPECT_NEAR(runtime.eval("(roo.math/sin 16777217)")->f64(), 0.10583256734754364, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sin 4294967296)")->f64(), -0.4619865795138349, 1e-15);
}

TEST_F(CosFunction, accepts_integer_and_floating_point_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/cos 0)")->f64(), 1.0);
  EXPECT_NEAR(runtime.eval("(roo.math/cos 1)")->f64(), 0.5403023058681398, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cos 0.5)")->f64(), 0.8775825618903728, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cos -0.5)")->f64(), 0.8775825618903728, 1e-15);
}

TEST_F(CosFunction, preserves_runtime_floating_point_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/cos (/ 10000000001 10000000000))")->f64(),
              0.5403023057839926,
              1e-15);
}

TEST_F(CosFunction, preserves_large_integer_angles)
{
  EXPECT_NEAR(runtime.eval("(roo.math/cos 16777217)")->f64(), 0.9943839639136522, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cos 4294967296)")->f64(), -0.886886915197821, 1e-15);
}
