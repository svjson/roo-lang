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

TEST_F(NumberFunction, parses_integer_and_double_text)
{
  expect_int(runtime.eval(R"((number "489"))"), 489);
  expect_double(runtime.eval(R"((number "48.12"))"), 48.12);
  expect_int(runtime.eval("(number '8')"), 8);
  expect_int(runtime.eval(R"((number :1))"), 1);
  expect_int(runtime.eval(R"((number :-1))"), -1);
}

TEST_F(NumberFunction, invalid_values_return_nil)
{
  EXPECT_EQ(*runtime.eval(R"((number "not-a-number"))"), *Roo::Constant::NIL);
  EXPECT_EQ(*runtime.eval("(number nil)"), *Roo::Constant::NIL);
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
