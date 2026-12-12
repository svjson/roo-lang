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
using CoshFunction = RooTest::RuntimeTestFixture;
using SinFunction = RooTest::RuntimeTestFixture;
using SinhFunction = RooTest::RuntimeTestFixture;
using TanFunction = RooTest::RuntimeTestFixture;
using TanhFunction = RooTest::RuntimeTestFixture;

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

TEST_F(SinFunction, rejects_nil_with_a_roo_type_error)
{
  EXPECT_THROW(runtime.eval("(roo.math/sin nil)"), Roo::TypeError);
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

TEST_F(CosFunction, rejects_nil_with_a_roo_type_error)
{
  EXPECT_THROW(runtime.eval("(roo.math/cos nil)"), Roo::TypeError);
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

TEST_F(CoshFunction, evaluates_zero_and_signed_inputs)
{
  EXPECT_NEAR(runtime.eval("(roo.math/cosh 0)")->f64(), 1.0, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cosh 1)")->f64(), 1.5430806348152437, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cosh -1)")->f64(), 1.5430806348152437, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cosh 0.5)")->f64(), 1.1276259652063807, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/cosh -0.5)")->f64(), 1.1276259652063807, 1e-15);
}

TEST_F(CoshFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/cosh 1.0000000001)")->f64(), 1.543080634932764, 1e-15);
}

TEST_F(CoshFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(1)},
                                     std::pair{"long-integer", Roo::Value::number(1LL)},
                                     std::pair{"single", Roo::Value::number(1.0f)},
                                     std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, number);
    const auto result = runtime.eval(std::string("(roo.math/cosh ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_NEAR(result->f64(), 1.5430806348152437, 1e-15);
  }
}

TEST_F(CoshFunction, propagates_nan)
{
  runtime.get_current_namespace().store(
    "nan",
    Roo::Value::number(std::numeric_limits<double>::quiet_NaN()));
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/cosh nan)")->f64()));
}

TEST_F(CoshFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/cosh)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/cosh 0 1)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/cosh \"0\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/cosh nil)"), Roo::TypeError);
}

TEST_F(SinhFunction, evaluates_zero_and_signed_inputs)
{
  EXPECT_NEAR(runtime.eval("(roo.math/sinh 0)")->f64(), 0.0, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sinh 1)")->f64(), 1.1752011936438014, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sinh -1)")->f64(), -1.1752011936438014, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sinh 0.5)")->f64(), 0.5210953054937474, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/sinh -0.5)")->f64(), -0.5210953054937474, 1e-15);
}

TEST_F(SinhFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/sinh 1.0000000001)")->f64(),
              1.1752011937981095,
              1e-15);
}

TEST_F(SinhFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(1)},
                                     std::pair{"long-integer", Roo::Value::number(1LL)},
                                     std::pair{"single", Roo::Value::number(1.0f)},
                                     std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, number);
    const auto result = runtime.eval(std::string("(roo.math/sinh ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_NEAR(result->f64(), 1.1752011936438014, 1e-15);
  }
}

TEST_F(SinhFunction, propagates_nan)
{
  runtime.get_current_namespace().store(
    "nan",
    Roo::Value::number(std::numeric_limits<double>::quiet_NaN()));
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/sinh nan)")->f64()));
}

TEST_F(SinhFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/sinh)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/sinh 0 1)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/sinh \"0\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/sinh nil)"), Roo::TypeError);
}

TEST_F(TanhFunction, evaluates_zero_and_signed_inputs)
{
  EXPECT_NEAR(runtime.eval("(roo.math/tanh 0)")->f64(), 0.0, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tanh 1)")->f64(), 0.7615941559557649, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tanh -1)")->f64(), -0.7615941559557649, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tanh 0.5)")->f64(), 0.46211715726000974, 1e-15);
  EXPECT_NEAR(runtime.eval("(roo.math/tanh -0.5)")->f64(), -0.46211715726000974, 1e-15);
}

TEST_F(TanhFunction, preserves_double_precision)
{
  EXPECT_NEAR(runtime.eval("(roo.math/tanh 1.0000000001)")->f64(),
              0.7615941559977624,
              1e-15);
}

TEST_F(TanhFunction, accepts_all_numeric_kinds)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(1)},
                                     std::pair{"long-integer", Roo::Value::number(1LL)},
                                     std::pair{"single", Roo::Value::number(1.0f)},
                                     std::pair{"wide", Roo::Value::number(1.0)}})
  {
    SCOPED_TRACE(name);
    runtime.get_current_namespace().store(name, number);
    const auto result = runtime.eval(std::string("(roo.math/tanh ") + name + ")");
    EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_NEAR(result->f64(), 0.7615941559557649, 1e-15);
  }
}

TEST_F(TanhFunction, propagates_nan)
{
  runtime.get_current_namespace().store(
    "nan",
    Roo::Value::number(std::numeric_limits<double>::quiet_NaN()));
  EXPECT_TRUE(std::isnan(runtime.eval("(roo.math/tanh nan)")->f64()));
}

TEST_F(TanhFunction, requires_one_numeric_argument)
{
  EXPECT_THROW(runtime.eval("(roo.math/tanh)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/tanh 0 1)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/tanh \"0\")"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(roo.math/tanh nil)"), Roo::TypeError);
}

TEST_F(CoshFunction, returns_positive_infinity_on_overflow)
{
  runtime.get_current_namespace().store(
    "infinity",
    Roo::Value::number(std::numeric_limits<double>::infinity()));
  for (const char* input : {"1000", "-1000", "infinity", "(- infinity)"})
  {
    SCOPED_TRACE(input);
    const auto result = runtime.eval(std::string("(roo.math/cosh ") + input + ")");
    EXPECT_EQ(result->f64(), std::numeric_limits<double>::infinity());
  }
}

TEST_F(CoshFunction, returns_one_for_negative_zero)
{
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/cosh -0.0)")->f64(), 1.0);
}

TEST_F(SinhFunction, preserves_sign_on_overflow)
{
  runtime.get_current_namespace().store(
    "infinity",
    Roo::Value::number(std::numeric_limits<double>::infinity()));
  for (const char* input : {"1000", "infinity"})
  {
    SCOPED_TRACE(input);
    const auto positive = runtime.eval(std::string("(roo.math/sinh ") + input + ")");
    const auto negative = runtime.eval(std::string("(roo.math/sinh (- ") + input + "))");
    EXPECT_EQ(positive->f64(), std::numeric_limits<double>::infinity());
    EXPECT_EQ(negative->f64(), -std::numeric_limits<double>::infinity());
  }
}

TEST_F(TanhFunction, approaches_signed_limits_without_overflow)
{
  runtime.get_current_namespace().store(
    "infinity",
    Roo::Value::number(std::numeric_limits<double>::infinity()));
  for (const char* input : {"1000", "infinity"})
  {
    SCOPED_TRACE(input);
    const auto positive = runtime.eval(std::string("(roo.math/tanh ") + input + ")");
    const auto negative = runtime.eval(std::string("(roo.math/tanh (- ") + input + "))");
    EXPECT_DOUBLE_EQ(positive->f64(), 1.0);
    EXPECT_DOUBLE_EQ(negative->f64(), -1.0);
  }
}

TEST_F(SinhFunction, preserves_signed_zero)
{
  const auto result = runtime.eval("(roo.math/sinh -0.0)");
  EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(result->f64(), 0.0);
  EXPECT_TRUE(std::signbit(result->f64()));
}

TEST_F(SinhFunction, preserves_tiny_inputs)
{
  runtime.get_current_namespace().store("tiny", Roo::Value::number(1e-20));
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/sinh tiny)")->f64(), 1e-20);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/sinh (- tiny))")->f64(), -1e-20);
}

TEST_F(TanhFunction, preserves_signed_zero)
{
  const auto result = runtime.eval("(roo.math/tanh -0.0)");
  EXPECT_EQ(result->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(result->f64(), 0.0);
  EXPECT_TRUE(std::signbit(result->f64()));
}

TEST_F(TanhFunction, preserves_tiny_inputs)
{
  runtime.get_current_namespace().store("tiny", Roo::Value::number(1e-20));
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/tanh tiny)")->f64(), 1e-20);
  EXPECT_DOUBLE_EQ(runtime.eval("(roo.math/tanh (- tiny))")->f64(), -1e-20);
}
