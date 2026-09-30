#include <cmath>
#include <limits>
#include <numbers>
#include <string>
#include <utility>

#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using AcosFunction = RooTest::RuntimeTestFixture;
using AsinFunction = RooTest::RuntimeTestFixture;
using AtanFunction = RooTest::RuntimeTestFixture;
using Atan2Function = RooTest::RuntimeTestFixture;
using CosFunction = RooTest::RuntimeTestFixture;
using SinFunction = RooTest::RuntimeTestFixture;
using TanFunction = RooTest::RuntimeTestFixture;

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

TEST_F(AtanFunction, returns_principal_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan 0)")->f64(), 0.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan 1)")->f64(), std::numbers::pi / 4);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan -1)")->f64(), -std::numbers::pi / 4);
  EXPECT_NEAR(runtime.eval("(roo.math/atan 0.5)")->f64(), 0.4636476090008061, 1e-15);
}

TEST_F(AtanFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/atan 1.0000000001)")->f64(),
              0.7853981634474483,
              1e-15);
}

TEST_F(AtanFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(1)},
                                     std::pair{"long-integer", Roo::Value::number(1LL)},
                                     std::pair{"single", Roo::Value::number(1.0f)},
                                     std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, number);
    const auto result = runtime.eval(std::string("(roo.math/atan ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_DOUBLE_EQ(result->f64(), std::numbers::pi / 4);
  }
}

TEST_F(AtanFunction, handles_signed_zero_and_infinity)
{
  const auto zero = runtime.eval("(roo.math/atan -0.0)");
  EXPECT_EQ(zero->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(zero->f64(), 0.0);
  EXPECT_TRUE(std::signbit(zero->f64()));
  runtime.get_current_namespace().store(
    "infinity",
    Roo::Value::number(std::numeric_limits<double>::infinity()));
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan infinity)")->f64(), std::numbers::pi / 2);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan (- infinity))")->f64(),
                   -std::numbers::pi / 2);
}

TEST_F(AtanFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/atan)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/atan 1 2)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/atan \"1\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/atan nil)"), Roo::TypeError);
}

TEST_F(Atan2Function, selects_quadrants_with_y_before_x)
{
  EXPECT_NEAR(runtime.eval("(roo.math/atan2 1 2)")->f64(), 0.4636476090008061, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/atan2 1 -2)")->f64(), 2.677945044588987, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/atan2 -1 -2)")->f64(), -2.677945044588987, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/atan2 -1 2)")->f64(), -0.4636476090008061, 1e-15);
}

TEST_F(Atan2Function, handles_axes_and_signed_zero)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan2 1 0)")->f64(), std::numbers::pi / 2);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan2 -1 0)")->f64(), -std::numbers::pi / 2);
  for (const char* x : {"1", "0.0", "-1", "-0.0"})
  {
    SCOPED_TRACE(x);
    const double angle = x[0] == '-' ? std::numbers::pi : 0.0;
    const auto positive = runtime.eval(std::string("(roo.math/atan2 0.0 ") + x + ")");
    const auto negative = runtime.eval(std::string("(roo.math/atan2 -0.0 ") + x + ")");
    EXPECT_EQ(positive->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_EQ(negative->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_DOUBLE_EQ(positive->f64(), angle);
    EXPECT_DOUBLE_EQ(negative->f64(), -angle);
    EXPECT_FALSE(std::signbit(positive->f64()));
    EXPECT_TRUE(std::signbit(negative->f64()));
  }
}

TEST_F(Atan2Function, preserves_precision_in_both_coordinates)
{
  EXPECT_NEAR(runtime.eval("(roo.math/atan2 1.0000000001 1)")->f64(),
              0.7853981634474483,
              1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/atan2 1 1.0000000001)")->f64(),
              0.7853981633474483,
              1e-15);
}

TEST_F(Atan2Function, accepts_mixed_numeric_kinds)
{
  for (const auto& [name, coordinate] : {std::pair{"integer", Roo::Value::number(1)},
                                         std::pair{"long-integer", Roo::Value::number(1LL)},
                                         std::pair{"single", Roo::Value::number(1.0f)},
                                         std::pair{"wide", Roo::Value::number(1.0)}})
  {
    runtime.get_current_namespace().store(name, coordinate);
  }
  for (const char* y : {"integer", "long-integer", "single", "wide"})
  {
    for (const char* x : {"integer", "long-integer", "single", "wide"})
    {
      const std::string expression = std::string("(roo.math/atan2 ") + y + " " + x + ")";
      SCOPED_TRACE(expression);
      const auto result = runtime.eval(expression);
      EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
      EXPECT_DOUBLE_EQ(result->f64(), std::numbers::pi / 4);
    }
  }
}

TEST_F(Atan2Function, handles_infinite_coordinates)
{
  runtime.get_current_namespace().store(
    "infinity",
    Roo::Value::number(std::numeric_limits<double>::infinity()));
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan2 infinity infinity)")->f64(),
                   std::numbers::pi / 4);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/atan2 infinity (- infinity))")->f64(),
                   3 * std::numbers::pi / 4);
}

TEST_F(Atan2Function, requires_two_numeric_arguments)
{
  for (const char* expression : {"(roo.math/atan2)",
                                 "(roo.math/atan2 1)",
                                 "(roo.math/atan2 1 2 3)",
                                 "(roo.math/atan2 \"1\" 1)",
                                 "(roo.math/atan2 1 \"1\")"})
  {
    SCOPED_TRACE(expression);
    EXPECT_THROW(runtime.eval(expression), Roo::NoMatchingSignatureException);
  }
  EXPECT_THROW(runtime.eval("(roo.math/atan2 nil 1)"), Roo::TypeError);
  EXPECT_THROW(runtime.eval("(roo.math/atan2 1 nil)"), Roo::TypeError);
}

TEST_F(TanFunction, accepts_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/tan 0)")->f64(), 0.0);
  EXPECT_NEAR(runtime.eval("(roo.math/tan 1)")->f64(), 1.5574077246549023, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tan 0.5)")->f64(), 0.5463024898437905, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tan -0.5)")->f64(), -0.5463024898437905, 1e-15);
}

TEST_F(TanFunction, preserves_double_precision_and_large_integer_angles)
{
  EXPECT_NEAR(runtime.eval("(roo.math/tan 1.0000000001)")->f64(), 1.557407724997454, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tan 16777217)")->f64(), 0.10643028366126553, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tan 4294967296)")->f64(), 0.5209081018077579, 1e-15);
}

TEST_F(TanFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, angle] : {std::pair{"integer", Roo::Value::number(1)},
                                    std::pair{"long-integer", Roo::Value::number(1LL)},
                                    std::pair{"single", Roo::Value::number(1.0f)},
                                    std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, angle);
    const auto result = runtime.eval(std::string("(roo.math/tan ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_NEAR(result->f64(), 1.5574077246549023, 1e-15);
  }
}

TEST_F(TanFunction, preserves_signed_zero)
{
  const auto result = runtime.eval("(roo.math/tan -0.0)");
  EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(result->f64(), 0.0);
  EXPECT_TRUE(std::signbit(result->f64()));
}

TEST_F(TanFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/tan)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/tan 1 2)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/tan \"1\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/tan nil)"), Roo::TypeError);
}

TEST_F(AcosFunction, returns_principal_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/acos 1)")->f64(), 0.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/acos 0)")->f64(), std::numbers::pi / 2);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/acos -1)")->f64(), std::numbers::pi);
  EXPECT_NEAR(runtime.eval("(roo.math/acos 0.5)")->f64(), 1.0471975511965979, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/acos -0.5)")->f64(), 2.0943951023931957, 1e-15);
}

TEST_F(AsinFunction, returns_principal_angles_in_radians)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/asin 1)")->f64(), std::numbers::pi / 2);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/asin 0)")->f64(), 0.0);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/asin -1)")->f64(), -std::numbers::pi / 2);
  EXPECT_NEAR(runtime.eval("(roo.math/asin 0.5)")->f64(), 0.5235987755982989, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/asin -0.5)")->f64(), -0.5235987755982989, 1e-15);
}

TEST_F(AsinFunction, preserves_signed_zero)
{
  const auto result = runtime.eval("(roo.math/asin -0.0)");
  EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(result->f64(), 0.0);
  EXPECT_TRUE(std::signbit(result->f64()));
}

TEST_F(AcosFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/acos 0.5000000001)")->f64(),
              1.0471975510811278,
              1e-15);
}

TEST_F(AcosFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(1)},
                                     std::pair{"long-integer", Roo::Value::number(1LL)},
                                     std::pair{"single", Roo::Value::number(1.0f)},
                                     std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, number);
    const auto result = runtime.eval(std::string("(roo.math/acos ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_DOUBLE_EQ(result->f64(), 0.0);
  }
}

TEST_F(AcosFunction, returns_nan_outside_the_domain)
{
  for (const auto& [name, number] :
       {std::pair{"above", std::nextafter(1.0, 2.0)},
        std::pair{"below", std::nextafter(-1.0, -2.0)},
        std::pair{"infinity", std::numeric_limits<double>::infinity()},
        std::pair{"negative-infinity", -std::numeric_limits<double>::infinity()},
        std::pair{"nan", std::numeric_limits<double>::quiet_NaN()}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, Roo::Value::number(number));
    const auto result = runtime.eval(std::string("(roo.math/acos ") + name + ")");
    EXPECT_TRUE(std::isnan(result->f64()));
  }
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/acos 2)")->f64()));
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/acos -2)")->f64()));
}

TEST_F(AcosFunction, accepts_inputs_just_inside_the_domain)
{
  runtime.get_current_namespace().store("positive",
                                        Roo::Value::number(std::nextafter(1.0, 0.0)));
  runtime.get_current_namespace().store("negative",
                                        Roo::Value::number(std::nextafter(-1.0, 0.0)));
  for (const char* name : {"positive", "negative"})
  {
    SCOPED_TRACE(name);
    const auto result = runtime.eval(std::string("(roo.math/acos ") + name + ")");
    EXPECT_GT(result->f64(), 0.0);
    EXPECT_LT(result->f64(), std::numbers::pi);
  }
}

TEST_F(AcosFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/acos)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/acos 0 1)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/acos \"0\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/acos nil)"), Roo::TypeError);
}

TEST_F(AsinFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/asin 0.5000000001)")->f64(),
              0.5235987757137689,
              1e-15);
}

TEST_F(AsinFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(1)},
                                     std::pair{"long-integer", Roo::Value::number(1LL)},
                                     std::pair{"single", Roo::Value::number(1.0f)},
                                     std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, number);
    const auto result = runtime.eval(std::string("(roo.math/asin ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_DOUBLE_EQ(result->f64(), std::numbers::pi / 2);
  }
}

TEST_F(AsinFunction, returns_nan_outside_the_domain)
{
  for (const auto& [name, number] :
       {std::pair{"above", std::nextafter(1.0, 2.0)},
        std::pair{"below", std::nextafter(-1.0, -2.0)},
        std::pair{"infinity", std::numeric_limits<double>::infinity()},
        std::pair{"negative-infinity", -std::numeric_limits<double>::infinity()},
        std::pair{"nan", std::numeric_limits<double>::quiet_NaN()}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, Roo::Value::number(number));
    const auto result = runtime.eval(std::string("(roo.math/asin ") + name + ")");
    EXPECT_TRUE(std::isnan(result->f64()));
  }
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/asin 2)")->f64()));
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/asin -2)")->f64()));
}

TEST_F(AsinFunction, accepts_inputs_just_inside_the_domain)
{
  runtime.get_current_namespace().store("positive",
                                        Roo::Value::number(std::nextafter(1.0, 0.0)));
  runtime.get_current_namespace().store("negative",
                                        Roo::Value::number(std::nextafter(-1.0, 0.0)));
  for (const char* name : {"positive", "negative"})
  {
    SCOPED_TRACE(name);
    const auto result = runtime.eval(std::string("(roo.math/asin ") + name + ")");
    EXPECT_GT(result->f64(), -std::numbers::pi / 2);
    EXPECT_LT(result->f64(), std::numbers::pi / 2);
  }
}

TEST_F(AsinFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/asin)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/asin 0 1)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/asin \"0\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/asin nil)"), Roo::TypeError);
}
