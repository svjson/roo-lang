#include <roo/form.h>
#include <roo/runtime/value.h>

#include <gtest/gtest.h>

TEST(to_AST, boolean)
{
  EXPECT_EQ(Roo::to_AST(*Roo::Constant::BOOL_TRUE), Roo::AST::B_TRUE);
  EXPECT_EQ(Roo::to_AST(*Roo::Constant::BOOL_FALSE), Roo::AST::B_FALSE);
}

TEST(to_AST, string)
{
  EXPECT_EQ(*Roo::to_AST(*Roo::Value::string("test-string")),
            *Roo::AST::String::make("test-string"));
}

TEST(to_AST, floating_number_preserves_double_precision)
{
  const auto original = Roo::Value::number(1.0000000001);
  const auto ast = Roo::to_AST(*original);

  EXPECT_EQ(ast->as<Roo::AST::Number>().double_value(), 1.0000000001);
  EXPECT_EQ(Roo::to_rt_value(*ast)->f64(), original->f64());
}

TEST(to_AST, floating_kinds_survive_roundtrip)
{
  using Roo::Value;
  using Roo::AST::Number;
  for (const auto& original : {Value::number(1.0000001f),
                               Value::number(1.0000000001),
                               Value::number(1.0f),
                               Value::number(1.0)})
  {
    const auto ast = Roo::to_AST(*original);
    const auto expected = original->num().num_type == Value::NumberType::FLOAT
                            ? Roo::AST::NumberType::FLOAT
                            : Roo::AST::NumberType::DOUBLE;
    EXPECT_EQ(ast->as<Number>().num_type, expected);
    const auto roundtrip = Roo::to_rt_value(*ast);
    EXPECT_EQ(roundtrip->num().num_type, original->num().num_type);
    EXPECT_EQ(roundtrip->f64(), original->f64());
  }
}
