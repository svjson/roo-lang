
#include <cmath>
#include <cstdlib>
#include <limits>
#include <locale>
#include <string>
#include <type_traits>

#include <roo/exception.h>
#include <roo/form.h>

#include <gtest/gtest.h>

TEST(Number, from_string)
{
  const std::string NUM1_STR = "123456789";
  const std::string NUM2_STR = "1103515245";
  const std::string NUM3_STR = "2147483648";
  auto num1 = Roo::AST::Number::make(NUM1_STR);
  auto num2 = Roo::AST::Number::make(NUM2_STR);
  auto num3 = Roo::AST::Number::make(NUM3_STR);

  EXPECT_EQ(num1->to_string(), NUM1_STR);
  EXPECT_EQ(num2->to_string(), NUM2_STR);
  EXPECT_EQ(num3->to_string(), NUM3_STR);
}

TEST(Number, equality)
{
  // Given
  Roo::AST::Number num1(25);
  Roo::AST::Number num2(25);
  Roo::AST::String str("25");
  Roo::AST::Number num3(28);

  EXPECT_EQ(num1, num2);
  EXPECT_EQ(num2, num1);
  EXPECT_NE(num1, str);
  EXPECT_NE(num1, num3);
}

TEST(Number, int_value)
{
  Roo::AST::Number num1(0);
  Roo::AST::Number num2(25);
  Roo::AST::Number num3(40);
  Roo::AST::Number num4(4000);

  EXPECT_EQ(num1.int_value(), 0);
  EXPECT_EQ(num2.int_value(), 25);
  EXPECT_EQ(num3.int_value(), 40);
  EXPECT_EQ(num4.int_value(), 4000);
}

TEST(Number, num_type_on_construction)
{
  ASSERT_TRUE(Roo::AST::Number(1).is_num_type(Roo::AST::NumberType::INT));
  ASSERT_TRUE(Roo::AST::Number(-1).is_num_type(Roo::AST::NumberType::INT));
  ASSERT_TRUE(Roo::AST::Number(45.0f).is_num_type(Roo::AST::NumberType::FLOAT));
  ASSERT_TRUE(Roo::AST::Number(1.0f).is_num_type(Roo::AST::NumberType::FLOAT));
  ASSERT_TRUE(Roo::AST::Number(1.0).is_num_type(Roo::AST::NumberType::DOUBLE));
  ASSERT_TRUE(Roo::AST::Number::make(1.0f)->is_num_type(Roo::AST::NumberType::FLOAT));
  ASSERT_TRUE(Roo::AST::Number::make(1.0)->is_num_type(Roo::AST::NumberType::DOUBLE));
  ASSERT_TRUE(Roo::AST::Number::make("1")->is_num_type(Roo::AST::NumberType::INT));
  ASSERT_TRUE(Roo::AST::Number::make("1.0")->is_num_type(Roo::AST::NumberType::FLOAT));
  Roo::AST::Pool pool;
  ASSERT_TRUE(Roo::AST::Number::make("1.0", pool)->is_num_type(Roo::AST::NumberType::FLOAT));
}

TEST(Number, preserves_double_precision_in_construction_and_parsing)
{
  constexpr double expected = 1.0000000001;
  Roo::AST::Pool pool;

  EXPECT_EQ(Roo::AST::Number(expected).double_value(), expected);
  EXPECT_EQ(Roo::AST::Number::make("1.0000000001")->double_value(), expected);
  EXPECT_EQ(Roo::AST::Number::make("1.0000000001", pool)->double_value(), expected);
  EXPECT_EQ(Roo::AST::Number::make("-1.0000000001", pool)->double_value(), -expected);
}

TEST(Number, decimal_literals_use_float_when_precision_fits)
{
  using namespace Roo::AST;
  Pool pool;
  for (const char* text : {"0.4",
                           "-0.4",
                           "00.4000",
                           "-00.4000",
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
    const auto number = Number::make(text);
    const auto pooled = Number::make(text, pool);
    EXPECT_EQ(number->num_type, NumberType::FLOAT);
    EXPECT_EQ(pooled->num_type, NumberType::FLOAT);
    EXPECT_EQ(number->float_value(), std::strtof(text, nullptr));
    EXPECT_EQ(pooled->float_value(), number->float_value());
  }
}

TEST(Number, decimal_literals_use_double_when_float_loses_precision)
{
  using namespace Roo::AST;
  Pool pool;
  for (const char* text : {"1.0000000001",
                           "-1.0000000001",
                           "0001.0000000001000",
                           "16777217.0",
                           "0.40000000000000000001",
                           "100000000000000000001.0"})
  {
    SCOPED_TRACE(text);
    const auto number = Number::make(text);
    const auto pooled = Number::make(text, pool);
    EXPECT_EQ(number->num_type, NumberType::DOUBLE);
    EXPECT_EQ(pooled->num_type, NumberType::DOUBLE);
    EXPECT_EQ(number->double_value(), std::strtod(text, nullptr));
    EXPECT_EQ(pooled->double_value(), number->double_value());
  }
}

TEST(Number, decimal_literals_use_double_beyond_float_range)
{
  using namespace Roo::AST;
  for (const char* text : {"10000000000000000000000000000000000000000.0",
                           "-10000000000000000000000000000000000000000.0",
                           "0.0000000000000000000000000000000000000000000001",
                           "-0.0000000000000000000000000000000000000000000001"})
  {
    SCOPED_TRACE(text);
    const auto number = Number::make(text);
    EXPECT_EQ(number->num_type, NumberType::DOUBLE);
    EXPECT_EQ(number->double_value(), std::strtod(text, nullptr));
  }
}

TEST(Number, decimal_zero_preserves_its_sign)
{
  using namespace Roo::AST;
  Pool pool;
  for (const char* text : {"0.0", "000.000", "-0.0", "-000.000"})
  {
    SCOPED_TRACE(text);
    for (const auto& number : {Number::make(text), Number::make(text, pool)})
    {
      EXPECT_EQ(number->num_type, NumberType::FLOAT);
      EXPECT_EQ(number->float_value(), 0.0f);
      EXPECT_EQ(std::signbit(number->float_value()), text[0] == '-');
    }
  }
}

TEST(Number, rejects_invalid_decimal_literals)
{
  using namespace Roo::AST;
  Pool pool;
  for (const auto& text : {std::string("0.4junk"),
                           std::string("0.4.0"),
                           std::string("0.4e1"),
                           std::string("+0.4"),
                           "1" + std::string(309, '0') + ".0",
                           "0." + std::string(400, '0') + "1"})
  {
    SCOPED_TRACE(text);
    EXPECT_THROW(Number::make(text), Roo::TypeError);
    EXPECT_THROW(Number::make(text, pool), Roo::TypeError);
  }
}

TEST(Number, decimal_literals_ignore_global_locale)
{
  struct CommaPoint : std::numpunct<char>
  {
    char do_decimal_point() const override { return ','; }
  };
  struct RestoreLocale
  {
    std::locale previous;
    ~RestoreLocale() { std::locale::global(previous); }
  };
  RestoreLocale restore{
    std::locale::global(std::locale(std::locale::classic(), new CommaPoint))};

  const auto single = Roo::AST::Number::make("0.4");
  EXPECT_EQ(single->num_type, Roo::AST::NumberType::FLOAT);
  EXPECT_EQ(single->float_value(), 0.4f);

  const auto wide = Roo::AST::Number::make("1.0000000001");
  EXPECT_EQ(wide->num_type, Roo::AST::NumberType::DOUBLE);
  EXPECT_EQ(wide->double_value(), 1.0000000001);
}

TEST(Number, numeric_accessors_return_the_requested_native_type)
{
  using Roo::AST::Number;
  const Number floating(1.0000000001);
  static_assert(std::is_same_v<decltype(floating.int_value()), int>);
  static_assert(std::is_same_v<decltype(floating.long_value()), long long>);
  static_assert(std::is_same_v<decltype(floating.float_value()), float>);
  static_assert(std::is_same_v<decltype(floating.double_value()), double>);

  EXPECT_EQ(floating.float_value(), 1.0f);
  EXPECT_EQ(floating.double_value(), 1.0000000001);

  const Number single(1.0000001f);
  EXPECT_EQ(single.float_value(), 1.0000001f);
  EXPECT_EQ(single.double_value(), static_cast<double>(1.0000001f));
  EXPECT_EQ(single.int_value(), 1);
  EXPECT_EQ(single.long_value(), 1LL);

  const Number integer(16777217);
  EXPECT_EQ(integer.float_value(), 16777216.0f);
  EXPECT_EQ(integer.double_value(), 16777217.0);

  const Number large(4294967297LL);
  EXPECT_EQ(large.float_value(), 4294967296.0f);
  EXPECT_EQ(large.double_value(), 4294967297.0);
}

TEST(Number, float_accessor_converts_long_without_intermediate_rounding)
{
  // This integer rounds to a float midpoint if first converted to double.
  const Roo::AST::Number above_midpoint((1LL << 62) + (1LL << 38) + 1);

  EXPECT_EQ(above_midpoint.float_value(), 0x1.000002p62f);
}

TEST(Number, double_literals_roundtrip_without_precision_loss)
{
  for (double expected : {1.0000000001,
                          3.141592653589793,
                          1e100,
                          1e-100,
                          std::numeric_limits<double>::min(),
                          std::numeric_limits<double>::denorm_min(),
                          std::numeric_limits<double>::max()})
  {
    Roo::AST::Number original(expected);
    const auto text = original.to_string();
    SCOPED_TRACE(text);
    EXPECT_EQ(text.find_first_of("eE"), std::string::npos);
    EXPECT_NE(text.find('.'), std::string::npos);
    auto parsed = Roo::AST::Number::make(text);
    EXPECT_EQ(parsed->num_type, Roo::AST::NumberType::DOUBLE);
    EXPECT_EQ(parsed->double_value(), expected);
    EXPECT_EQ(std::signbit(parsed->double_value()), std::signbit(expected));
  }
  EXPECT_EQ(Roo::AST::Number(1.5).to_string(), "1.5");
  EXPECT_EQ(Roo::AST::Number(1.0).to_string(), "1.0");
}

TEST(Number, equality_uses_the_tagged_payload)
{
  using Roo::AST::Number;
  EXPECT_NE(Number(1.0000000001), Number(1.0));
  EXPECT_NE(Number(9007199254740993LL), Number(9007199254740992LL));
  EXPECT_NE(Number(9007199254740993LL), Number(9007199254740992.0));
  EXPECT_EQ(Number(42), Number(42LL));
  EXPECT_EQ(Number(42), Number(42.0));
  EXPECT_EQ(Number(42), Number(42.0f));
  EXPECT_EQ(Number(42.0f), Number(42.0));
  EXPECT_EQ(Number(42.0), Number(42.0f));
  EXPECT_NE(Number(1.0000000001), Number(1.0f));
  EXPECT_NE(Number(1.0f), Number(1.0000000001));
  EXPECT_NE(Number(16777217), Number(16777216.0f));
  EXPECT_NE(Number(16777216.0f), Number(16777217));
  EXPECT_NE(Number(std::numeric_limits<long long>::max()), Number(0x1p63));
  EXPECT_FALSE(Number(42).has_value(42.0000000001));
  EXPECT_TRUE(Number(1.0000000001).has_value(1.0000000001));
}

TEST(Number, arithmetic_preserves_integer_payloads)
{
  using Roo::AST::Number;
  Number integer(16777217);
  EXPECT_EQ((integer + Number(1))->int_value(), 16777218);
  EXPECT_EQ((integer - Number(1))->int_value(), 16777216);
  EXPECT_EQ((integer * Number(2))->int_value(), 33554434);
  EXPECT_EQ((integer / Number(1))->int_value(), 16777217);
  EXPECT_EQ(integer.flip_sign()->int_value(), -16777217);

  Number large(9007199254740993LL);
  EXPECT_EQ((large + Number(1))->long_value(), 9007199254740994LL);
  EXPECT_EQ((large - Number(1))->long_value(), 9007199254740992LL);
  EXPECT_EQ((large * Number(2))->long_value(), 18014398509481986LL);
  EXPECT_EQ((large / Number(1))->long_value(), 9007199254740993LL);
  EXPECT_EQ(large.flip_sign()->long_value(), -9007199254740993LL);
}

TEST(Number, arithmetic_preserves_double_precision)
{
  using Roo::AST::Number;
  Number floating(1.0000000001);
  EXPECT_EQ((floating + Number(1))->double_value(), 2.0000000001);
  EXPECT_EQ((floating - Number(1))->double_value(), 1.0000000001 - 1.0);
  EXPECT_EQ((floating * Number(2))->double_value(), 2.0000000002);
  EXPECT_EQ((floating / Number(2))->double_value(), 0.50000000005);
  EXPECT_EQ(floating.flip_sign()->double_value(), -1.0000000001);
  EXPECT_EQ((Number(1) / Number(3))->double_value(), 1.0 / 3.0);
}

TEST(Number, arithmetic_promotes_native_numeric_kinds)
{
  using Roo::AST::Number;
  using Roo::AST::NumberType;
  const Number left[] = {Number(6), Number(6LL), Number(6.0f), Number(6.0)};
  const Number right[] = {Number(2), Number(2LL), Number(2.0f), Number(2.0)};
  const NumberType kinds[] = {NumberType::INT,
                              NumberType::LONG,
                              NumberType::FLOAT,
                              NumberType::DOUBLE};

  for (int i = 0; i < 4; ++i)
  {
    for (int j = 0; j < 4; ++j)
    {
      SCOPED_TRACE(::testing::Message() << i << ", " << j);
      Number lhs = left[i];
      const auto expected = kinds[i > j ? i : j];
      const auto sum = lhs + right[j];
      const auto difference = lhs - right[j];
      const auto product = lhs * right[j];
      const auto quotient = lhs / right[j];
      EXPECT_EQ(sum->num_type, expected);
      EXPECT_EQ(difference->num_type, expected);
      EXPECT_EQ(product->num_type, expected);
      EXPECT_EQ(quotient->num_type, expected);
      EXPECT_EQ(sum->double_value(), 8.0);
      EXPECT_EQ(difference->double_value(), 4.0);
      EXPECT_EQ(product->double_value(), 12.0);
      EXPECT_EQ(quotient->double_value(), 3.0);
    }
  }
  EXPECT_EQ((Number(1) / Number(3))->num_type, NumberType::DOUBLE);
}

TEST(Number, floating_negation_preserves_kind)
{
  using Roo::AST::Number;
  for (Number number : {Number(1.0000001f), Number(1.0000000001), Number(0.0f), Number(0.0)})
  {
    const auto negative = number.flip_sign();
    EXPECT_EQ(negative->num_type, number.num_type);
    EXPECT_EQ(negative->double_value(), -number.double_value());
    EXPECT_TRUE(std::signbit(negative->double_value()));
  }
}

TEST(Number, single_precision_text_roundtrips_at_single_precision)
{
  using Roo::AST::Number;
  for (float expected : {1.0000001f,
                         0.1f,
                         -0.0f,
                         std::numeric_limits<float>::min(),
                         std::numeric_limits<float>::denorm_min(),
                         std::numeric_limits<float>::max()})
  {
    const auto text = Number(expected).to_string();
    SCOPED_TRACE(text);
    EXPECT_EQ(text.find_first_of("eE"), std::string::npos);
    EXPECT_NE(text.find('.'), std::string::npos);
    const auto parsed = Number::make(text);
    EXPECT_EQ(parsed->float_value(), expected);
    EXPECT_EQ(std::signbit(parsed->float_value()), std::signbit(expected));
  }
  EXPECT_EQ(Number(0.1f).to_string(), "0.1");
}
