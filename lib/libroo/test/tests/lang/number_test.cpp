#include <cmath>
#include <cstdlib>
#include <limits>
#include <string>
#include <utility>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using NumberFunction = RooTest::RuntimeTestFixture;

namespace
{
  void expect_int(const Roo::sptr_val& value, int expected)
  {
    ASSERT_EQ(value->type, Roo::Value::Type::NUMBER);
    ASSERT_EQ(value->num().num_type, Roo::Value::NumberType::INT);
    EXPECT_EQ(value->num().int_value, expected);
  }

  void expect_double(const Roo::sptr_val& value, double expected)
  {
    ASSERT_EQ(value->type, Roo::Value::Type::NUMBER);
    ASSERT_EQ(value->num().num_type, Roo::Value::NumberType::DOUBLE);
    EXPECT_EQ(value->num().double_value, expected);
  }

  void expect_float(const Roo::sptr_val& value, float expected)
  {
    ASSERT_EQ(value->type, Roo::Value::Type::NUMBER);
    ASSERT_EQ(value->num().num_type, Roo::Value::NumberType::FLOAT);
    EXPECT_EQ(value->num().float_value, expected);
  }
} // namespace

TEST_F(NumberFunction, preserves_existing_numbers)
{
  for (const auto& [name, number] : {std::pair{"integer", Roo::Value::number(4)},
                                     std::pair{"long-integer", Roo::Value::number(4LL)},
                                     std::pair{"single", Roo::Value::number(4.5f)},
                                     std::pair{"wide", Roo::Value::number(4.5)}})
  {
    runtime.get_current_namespace().store(name, number);
    EXPECT_EQ(runtime.eval(std::string("(number ") + name + ")"), number);
  }
}

TEST_F(NumberFunction, parses_numeric_text)
{
  expect_int(runtime.eval(R"((number "489"))"), 489);
  expect_float(runtime.eval(R"((number "48.12"))"), 48.12f);
  expect_int(runtime.eval("(number '8')"), 8);
  expect_int(runtime.eval(R"((number :1))"), 1);
  expect_int(runtime.eval(R"((number :-1))"), -1);
}

TEST_F(NumberFunction, parses_formatted_numbers_without_changing_their_value)
{
  using Roo::Value;
  for (const auto& number : {Value::number(0.2f),
                             Value::number(0.2),
                             Value::number(-0.4f),
                             Value::number(-0.4),
                             Value::number(18.4f),
                             Value::number(18.4),
                             Value::number(std::nextafter(1.0f, 0.0f)),
                             Value::number(std::nextafter(1.0, 0.0)),
                             Value::number(std::numeric_limits<float>::min()),
                             Value::number(std::numeric_limits<double>::min()),
                             Value::number(std::numeric_limits<float>::denorm_min()),
                             Value::number(std::numeric_limits<double>::denorm_min()),
                             Value::number(-std::numeric_limits<double>::denorm_min()),
                             Value::number(15.0f),
                             Value::number(15.0),
                             Value::number(std::numeric_limits<long long>::max()),
                             Value::number(std::numeric_limits<long long>::min())})
  {
    SCOPED_TRACE(number->to_string());
    const auto parsed = runtime.eval("(number \"" + number->to_string() + "\")");
    ASSERT_EQ(parsed->type, Value::Type::NUMBER);
    EXPECT_TRUE(*number == *parsed);
  }
  EXPECT_EQ(runtime.eval("(let [n (/ 2000 10000)] (= n (number (str n))))"),
            Roo::Constant::BOOL_TRUE);
}

TEST_F(NumberFunction, invalid_values_return_nil)
{
  for (const char* text : {"",
                           "not-a-number",
                           "10.4junk",
                           "10.4.0",
                           "10.4e",
                           "NaN",
                           "Infinity",
                           "9223372036854775808",
                           "-9223372036854775809"})
  {
    SCOPED_TRACE(text);
    EXPECT_EQ(runtime.eval(std::string("(number \"") + text + "\")"), Roo::Constant::NIL);
  }
  EXPECT_EQ(*runtime.eval("(number nil)"), *Roo::Constant::NIL);
}

TEST_F(NumberFunction, decimal_text_matches_float_literals)
{
  for (const char* text : {"10.4",
                           "18.4",
                           "23.4",
                           "0.4",
                           "-0.4",
                           "00.4000",
                           "15.0",
                           "00100.000",
                           "0.00125",
                           "123.4500",
                           "1.0000001",
                           "16777216.0",
                           "100000000000000000000.0",
                           "0.000000000000000000000000000000000000000000001"})
  {
    SCOPED_TRACE(text);
    const auto parsed = runtime.eval(std::string("(number \"") + text + "\")");
    expect_float(parsed, std::strtof(text, nullptr));
    EXPECT_EQ(*parsed, *runtime.eval(text));
  }
  EXPECT_EQ(
    runtime.eval("(= {:x 18.4 :y 23.4} {:x (number \"18.4\") :y (number \"23.4\")})"),
    Roo::Constant::BOOL_TRUE);
}

TEST_F(NumberFunction, decimal_text_matches_double_literals)
{
  for (const char* text : {"1.0000000001",
                           "-1.0000000001",
                           "0001.0000000001000",
                           "16777217.0",
                           "0.40000000000000000001",
                           "100000000000000000001.0",
                           "10000000000000000000000000000000000000000.0",
                           "0.0000000000000000000000000000000000000000000001"})
  {
    SCOPED_TRACE(text);
    const auto parsed = runtime.eval(std::string("(number \"") + text + "\")");
    expect_double(parsed, std::strtod(text, nullptr));
    EXPECT_EQ(*parsed, *runtime.eval(text));
  }
}

TEST_F(NumberFunction, decimal_notation_preserves_precision_selection)
{
  for (const char* text : {"10.4",
                           "+10.4",
                           "  +0010.4000  ",
                           "1.04e1",
                           "104E-1",
                           "0.0104e+3",
                           "104000000000000000000E-19"})
  {
    SCOPED_TRACE(text);
    expect_float(runtime.eval(std::string("(number \"") + text + "\")"), 10.4f);
  }
  expect_float(runtime.eval(R"((number ".4"))"), 0.4f);
  expect_float(runtime.eval(R"((number "4."))"), 4.0f);
  expect_float(runtime.eval(R"((number "1e-45"))"),
               std::numeric_limits<float>::denorm_min());
  expect_double(runtime.eval(R"((number "  +1.0000000001e0  "))"), 1.0000000001);
  expect_double(runtime.eval(R"((number "40000000000000000001e-20"))"), 0.4);
  expect_double(runtime.eval(R"((number "1e-46"))"), 1e-46);
}

TEST_F(NumberFunction, decimal_zero_retains_its_sign)
{
  for (const char* text : {"0.0", "000.000", "-0.0", "-000.000", "0e1000", "-0e-1000"})
  {
    SCOPED_TRACE(text);
    const auto parsed = runtime.eval(std::string("(number \"") + text + "\")");
    expect_float(parsed, 0.0f);
    EXPECT_EQ(std::signbit(parsed->f32()), text[0] == '-');
  }
}

TEST_F(NumberFunction, textual_kinds_share_precision_selection)
{
  expect_float(runtime.eval("(number :10.4)"), 10.4f);
  expect_float(runtime.eval("(number '10.4)"), 10.4f);
  expect_double(runtime.eval("(number :1.0000000001)"), 1.0000000001);
  expect_double(runtime.eval("(number '1.0000000001)"), 1.0000000001);
}

TEST_F(NumberFunction, parses_double_precision_text)
{
  expect_double(runtime.eval(R"((number "1.0000000001"))"), 1.0000000001);
  expect_double(runtime.eval(R"((number "1e100"))"), 1e100);
}

TEST_F(NumberFunction, parses_finite_double_range)
{
  expect_double(runtime.eval(R"((number "4.9406564584124654e-324"))"),
                std::numeric_limits<double>::denorm_min());
  expect_double(runtime.eval(R"((number "1.7976931348623157e308"))"),
                std::numeric_limits<double>::max());
  EXPECT_EQ(runtime.eval(R"((number "1e309"))"), Roo::Constant::NIL);
  EXPECT_EQ(runtime.eval(R"((number "1e-400"))"), Roo::Constant::NIL);
}
