#include <cmath>
#include <limits>
#include <string>
#include <utility>

#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using DegreesToRadiansFunction = RooTest::RuntimeTestFixture;
using RadiansToDegreesFunction = RooTest::RuntimeTestFixture;
using AngleConversion = RooTest::RuntimeTestFixture;

TEST_F(DegreesToRadiansFunction, converts_degrees_without_wrapping)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/degrees->radians 0)")->f64(), 0.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/degrees->radians 180)")->f64(),
                   3.141592653589793);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/degrees->radians -90)")->f64(),
                   -1.5707963267948966);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/degrees->radians 450)")->f64(),
                   7.853981633974483);
}

TEST_F(DegreesToRadiansFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/degrees->radians 180.00000001)")->f64(),
              3.141592653764326,
              1e-15);
}

TEST_F(DegreesToRadiansFunction, avoids_intermediate_overflow)
{
  runtime.get_current_namespace().store(
    "largest",
    Roo::Value::number(std::numeric_limits<double>::max()));
  const double radians = runtime.eval("(roo.math/degrees->radians largest)")->f64();
  EXPECT_TRUE(std::isfinite(radians));
  EXPECT_GT(radians, 0.0);
}

TEST_F(RadiansToDegreesFunction, converts_radians_without_wrapping)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/radians->degrees 0)")->f64(), 0.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/radians->degrees roo.math/PI)")->f64(), 180.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/radians->degrees (/ roo.math/PI -2))")->f64(),
                   -90.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/radians->degrees (* roo.math/PI 3))")->f64(),
                   540.0);
}

TEST_F(RadiansToDegreesFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/radians->degrees 1.0000000001)")->f64(),
              57.2957795188119,
              1e-13);
}

TEST_F(AngleConversion, accepts_all_numeric_kinds)
{
  for (const auto& [name, angle] : {std::pair{"integer", Roo::Value::number(1)},
                                    std::pair{"long-integer", Roo::Value::number(1LL)},
                                    std::pair{"single", Roo::Value::number(1.0f)},
                                    std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, angle);
    const auto radians =
      runtime.eval(std::string("(roo.math/degrees->radians ") + name + ")");
    const auto degrees =
      runtime.eval(std::string("(roo.math/radians->degrees ") + name + ")");
    EXPECT_EQ(radians->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_EQ(degrees->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_DOUBLE_EQ(radians->f64(), 0.017453292519943295);
    EXPECT_DOUBLE_EQ(degrees->f64(), 57.29577951308232);
  }
}

TEST_F(AngleConversion, preserves_signed_zero)
{
  for (const char* function : {"roo.math/degrees->radians", "roo.math/radians->degrees"})
  {
    SCOPED_TRACE(function);
    const auto result = runtime.eval(std::string("(") + function + " -0.0)");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_EQ(result->f64(), 0.0);
    EXPECT_TRUE(std::signbit(result->f64()));
  }
}

TEST_F(AngleConversion, requires_one_numeric_argument)
{
  for (const char* function : {"roo.math/degrees->radians", "roo.math/radians->degrees"})
  {
    SCOPED_TRACE(function);
    EXPECT_THROW(runtime.eval(std::string("(") + function + ")"),
                 Roo::NoMatchingSignatureException);
    EXPECT_THROW(runtime.eval(std::string("(") + function + " 1 2)"),
                 Roo::NoMatchingSignatureException);
    EXPECT_THROW(runtime.eval(std::string("(") + function + " \"not-an-angle\")"),
                 Roo::NoMatchingSignatureException);
    EXPECT_THROW(runtime.eval(std::string("(") + function + " nil)"), Roo::TypeError);
  }
}
