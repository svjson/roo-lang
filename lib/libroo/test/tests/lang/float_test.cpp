#include <limits>

#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using FloatFunction = RooTest::RuntimeTestFixture;

namespace
{
  void expect_float_value(const Roo::sptr_val& value, float expected)
  {
    ASSERT_NE(value, nullptr);
    ASSERT_EQ(value->type, Roo::Value::Type::NUMBER);
    EXPECT_EQ(value->num().num_type, Roo::Value::NumberType::FLOAT);
    EXPECT_EQ(value->num().get_float(), expected);
  }
} // namespace

TEST_F(FloatFunction, char_to_float_parses_character_text)
{
  expect_float_value(runtime.eval("(float '8')"), 8.0f);
  expect_float_value(runtime.eval("(float '0')"), 0.0f);
}

TEST_F(FloatFunction, number_to_float)
{
  expect_float_value(runtime.eval("(float 12)"), 12.0f);
  expect_float_value(runtime.eval("(float 12.5)"), 12.5f);
}

TEST_F(FloatFunction, converts_to_single_precision)
{
  expect_float_value(runtime.eval("(float 1.0000000001)"), 1.0f);
  expect_float_value(runtime.eval("(float (/ 1 3))"), 1.0f / 3.0f);
  expect_float_value(runtime.eval("(float 16777217)"), 16777216.0f);
  expect_float_value(runtime.eval("(float 4294967296)"), 4294967296.0f);
  expect_float_value(runtime.eval(R"((float "1.0000000001"))"), 1.0f);
  // Direct text-to-float conversion must not round through double first.
  expect_float_value(runtime.eval(R"((float "1.000000059604644775390625000001"))"),
                     0x1.000002p0f);
}

TEST_F(FloatFunction, parses_finite_float_range)
{
  expect_float_value(runtime.eval(R"((float "1.401298464324817e-45"))"),
                     std::numeric_limits<float>::denorm_min());
  expect_float_value(runtime.eval(R"((float "3.4028234663852886e38"))"),
                     std::numeric_limits<float>::max());
  EXPECT_EQ(*runtime.eval(R"((float "1e39"))"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval(R"((float "1e-100"))"), *Roo::Constant::NIL);
}

TEST_F(FloatFunction, string_to_float)
{
  expect_float_value(runtime.eval(R"((float "16"))"), 16.0f);
  expect_float_value(runtime.eval(R"((float "-16.5"))"), -16.5f);
  expect_float_value(runtime.eval(R"((float :1))"), 1.0f);
  expect_float_value(runtime.eval(R"((float :-1))"), -1.0f);
  expect_float_value(runtime.eval(R"((float " 16.25 "))"), 16.25f);
}

TEST_F(FloatFunction, nil_returns_nil)
{
  EXPECT_EQ(*runtime.eval("(float nil)"), *Roo::Constant::NIL);
}

TEST_F(FloatFunction, malformed_strings_return_nil)
{
  EXPECT_EQ(*runtime.eval(R"((float ""))"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval(R"((float "abc"))"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval(R"((float "12abc"))"), *Roo::Constant::NIL);
}
