
#include <charconv>
#include <cmath>
#include <limits>
#include <type_traits>

#include <roo/runtime/pool.h>
#include <roo/runtime/value.h>

#include <gtest/gtest.h>

TEST(Value_keyword, equals)
{
  auto kind = Roo::Value::keyword("kind");
  auto kind_ = Roo::Value::keyword("kind");
  auto value = Roo::Value::keyword("value");

  EXPECT_TRUE(*kind == *kind);
  EXPECT_TRUE(*kind == *kind_);
  EXPECT_FALSE(*kind == *value);
  EXPECT_FALSE(*value == *kind);
}

TEST(Value_keyword, context_free_factory_does_not_pool)
{
  auto first = Roo::Value::keyword("kind");
  auto second = Roo::Value::keyword("kind");

  EXPECT_NE(first.get(), second.get());
  EXPECT_EQ(*first, *second);
}

TEST(Value_keyword, explicit_pool_reuses_keyword)
{
  Roo::KeywordPool pool;

  auto first = Roo::Value::keyword("kind", pool);
  auto second = Roo::Value::keyword("kind", pool);

  EXPECT_EQ(first.get(), second.get());
}

TEST(Value_string, to_string_escapes_edn_string_content)
{
  auto map = Roo::Value::map(
    {Roo::Value::keyword("example"), Roo::Value::string("=> \"source text\"\nnext")});

  EXPECT_EQ(map->to_string(), R"({:example "=> \"source text\"\nnext"})");
}

TEST(ValueFactory, root_namespace_forwards_to_value_factories)
{
  EXPECT_EQ(*Roo::boolean(true), *Roo::Value::boolean(true));
  EXPECT_EQ(*Roo::number(42), *Roo::Value::number(42));
  EXPECT_EQ(*Roo::string("thing"), *Roo::Value::string("thing"));
  EXPECT_EQ(*Roo::character('x'), *Roo::Value::character('x'));
  EXPECT_EQ(*Roo::keyword("kind"), *Roo::Value::keyword("kind"));
  EXPECT_EQ(*Roo::symbol("name"), *Roo::Value::symbol("name"));

  Roo::sptr_val_v values{Roo::number(1), Roo::number(2)};
  EXPECT_EQ(*Roo::list(values), *Roo::Value::list(values));
  EXPECT_EQ(*Roo::vector(values), *Roo::Value::vector(values));

  Roo::sptr_val_v entries{Roo::keyword("name"), Roo::string("Gonzo")};
  EXPECT_EQ(*Roo::map(entries), *Roo::Value::map(entries));
}

TEST(ValueFactory, floating_factories_preserve_native_kinds)
{
  using Roo::Value;
  static_assert(std::is_same_v<decltype(Value::Number::float_value), float>);
  static_assert(std::is_same_v<decltype(Value::Number::double_value), double>);
  EXPECT_EQ(Value::number(1.0f)->num().num_type, Value::NumberType::FLOAT);
  EXPECT_EQ(Value::number(1.0)->num().num_type, Value::NumberType::DOUBLE);
  EXPECT_EQ(Roo::number(1.0f)->num().num_type, Value::NumberType::FLOAT);
  EXPECT_EQ(Roo::number(1.0)->num().num_type, Value::NumberType::DOUBLE);
  EXPECT_TRUE(std::signbit(Value::number(-0.0f)->f32()));
  EXPECT_TRUE(std::signbit(Value::number(-0.0)->f64()));
  EXPECT_TRUE(Value::number(1.0f)->is_number(1.0f));
  EXPECT_FALSE(Value::number(1.0f)->is_number(1.0));
  EXPECT_TRUE(Value::number(1.0)->is_number(1.0));
  EXPECT_FALSE(Value::number(1.0)->is_number(1.0f));
}

TEST(ValueNumber, accessors_convert_directly_to_the_requested_type)
{
  using Roo::Value;
  const auto large = Value::number((1LL << 62) + (1LL << 38) + 1);
  EXPECT_EQ(large->f32(), 0x1.000002p62f);
  EXPECT_EQ(Value::number(4294967297LL)->f32(), 4294967296.0f);
  EXPECT_EQ(Value::number(1.0000001f)->f64(), static_cast<double>(1.0000001f));
  EXPECT_EQ(Value::number(1.0000000001)->f32(), 1.0f);
  EXPECT_EQ(Value::number(1.0000000001)->f64(), 1.0000000001);
  for (auto number : {Value::number(12.75f), Value::number(12.75)})
  {
    EXPECT_EQ(number->num().get_int(), 12);
    EXPECT_EQ(number->num().get_long(), 12L);
    EXPECT_EQ(number->num().get_unsigned_short(), 12);
  }
}

TEST(ValueNumber, get_int_truncates_toward_zero)
{
  using Roo::Value;
  for (const auto& number : {Value::number(1), Value::number(1LL),
                             Value::number(1.0f), Value::number(1.0),
                             Value::number(1.0000000001), Value::number(1.7f),
                             Value::number(1.7)})
    EXPECT_EQ(number->num().get_int(), 1);

  for (const auto& number : {Value::number(-1.7f), Value::number(-1.7)})
    EXPECT_EQ(number->num().get_int(), -1);

  for (const auto& number : {Value::number(-0.7f), Value::number(-0.7),
                             Value::number(-0.0f), Value::number(-0.0),
                             Value::number(std::numeric_limits<float>::denorm_min()),
                             Value::number(std::numeric_limits<double>::denorm_min())})
    EXPECT_EQ(number->num().get_int(), 0);
}

TEST(ValueNumber, get_int_normalizes_integer_boundaries)
{
  using Roo::Value;
  const int min = std::numeric_limits<int>::min();
  const int max = std::numeric_limits<int>::max();
  for (const auto& number : {Value::number(min), Value::number(static_cast<long long>(min)),
                             Value::number(static_cast<double>(min)),
                             Value::number(static_cast<double>(min) - 0.75)})
    EXPECT_EQ(number->num().get_int(), min);
  for (const auto& number : {Value::number(max), Value::number(static_cast<long long>(max)),
                             Value::number(static_cast<double>(max)),
                             Value::number(static_cast<double>(max) + 0.75)})
    EXPECT_EQ(number->num().get_int(), max);

  const float upper = static_cast<float>(max);
  const float below_upper = std::nextafter(upper, 0.0f);
  EXPECT_EQ(Value::number(below_upper)->num().get_int(), static_cast<int>(below_upper));
  EXPECT_EQ(Value::number(static_cast<float>(min))->num().get_int(), min);
  EXPECT_EQ(Value::number(upper)->num().get_int(), min);
  EXPECT_EQ(Value::number(static_cast<double>(max) + 1.0)->num().get_int(), min);
  EXPECT_EQ(Value::number(static_cast<double>(min) - 1.0)->num().get_int(), max);
  EXPECT_EQ(Value::number(static_cast<long long>(max) + 1)->num().get_int(), min);
  EXPECT_EQ(Value::number(static_cast<long long>(min) - 1)->num().get_int(), max);
  EXPECT_EQ(Value::number(std::numeric_limits<long long>::max())->num().get_int(), -1);
  EXPECT_EQ(Value::number(std::numeric_limits<long long>::min())->num().get_int(), 0);
  EXPECT_EQ(Value::number(4294967297LL)->num().get_int(), 1);
  EXPECT_EQ(Value::number(4294967297.75)->num().get_int(), 1);
  EXPECT_EQ(Value::number(-4294967297.75)->num().get_int(), -1);
  EXPECT_EQ(Value::number(4294967808.0f)->num().get_int(), 512);
  EXPECT_EQ(Value::number(-4294967808.0f)->num().get_int(), -512);
  EXPECT_EQ(Value::number(0x1p64)->num().get_int(), 0);
  EXPECT_EQ(Value::number(std::numeric_limits<double>::max())->num().get_int(), 0);
}

TEST(ValueNumber, integer_accessors_normalize_nonfinite_numbers_to_zero)
{
  using Roo::Value;
  for (const auto& number : {Value::number(std::numeric_limits<float>::quiet_NaN()),
                             Value::number(std::numeric_limits<double>::quiet_NaN()),
                             Value::number(std::numeric_limits<float>::infinity()),
                             Value::number(std::numeric_limits<double>::infinity()),
                             Value::number(-std::numeric_limits<float>::infinity()),
                             Value::number(-std::numeric_limits<double>::infinity())})
  {
    EXPECT_EQ(number->num().get_int(), 0);
    EXPECT_EQ(number->num().get_long(), 0L);
    EXPECT_EQ(number->num().get_unsigned_short(), 0);
  }
}

TEST(ValueNumber, get_long_normalizes_to_native_width)
{
  using Roo::Value;
  const double limit = std::ldexp(1.0, std::numeric_limits<long>::digits);
  const double modulus = 2.0 * limit;
  EXPECT_EQ(Value::number(limit)->num().get_long(), std::numeric_limits<long>::min());
  EXPECT_EQ(Value::number(-limit)->num().get_long(), std::numeric_limits<long>::min());
  EXPECT_EQ(Value::number(modulus)->num().get_long(), 0L);
  EXPECT_EQ(Value::number(modulus + 4096)->num().get_long(), 4096L);
  EXPECT_EQ(Value::number(-modulus - 4096)->num().get_long(), -4096L);
  const float stride = std::ldexp(1.0f, std::numeric_limits<long>::digits + 1 - 23);
  EXPECT_EQ(Value::number(static_cast<float>(modulus) + stride)->num().get_long(),
            static_cast<long>(stride));
  for (const auto& number : {Value::number(-1.7f), Value::number(-1.7)})
    EXPECT_EQ(number->num().get_long(), -1L);
  for (const auto& number : {Value::number(-0.7f), Value::number(-0.7),
                             Value::number(std::numeric_limits<float>::max()),
                             Value::number(std::numeric_limits<double>::max())})
    EXPECT_EQ(number->num().get_long(), 0L);

  // Values immediately inside the range must avoid intermediate narrowing.
  const double below = std::nextafter(limit, 0.0);
  EXPECT_EQ(Value::number(below)->num().get_long(), static_cast<long>(below));
  const long long exact = (1LL << 62) + 1;
  EXPECT_EQ(Value::number(exact)->num().get_long(), static_cast<long>(exact));
}

TEST(ValueNumber, get_unsigned_short_wraps_negative_and_oversized_numbers)
{
  using Roo::Value;
  const unsigned short max = std::numeric_limits<unsigned short>::max();
  const double modulus = std::ldexp(1.0, std::numeric_limits<unsigned short>::digits);
  for (const auto& number : {Value::number(-1), Value::number(-1LL),
                             Value::number(-1.7f), Value::number(-1.7)})
    EXPECT_EQ(number->num().get_unsigned_short(), max);
  EXPECT_EQ(Value::number(modulus)->num().get_unsigned_short(), 0);
  EXPECT_EQ(Value::number(modulus + 1.75)->num().get_unsigned_short(), 1);
  EXPECT_EQ(Value::number(-modulus - 1.75)->num().get_unsigned_short(), max);
  EXPECT_EQ(Value::number(static_cast<float>(modulus + 1.75))->num().get_unsigned_short(), 1);
  EXPECT_EQ(Value::number(-0.7)->num().get_unsigned_short(), 0);
  EXPECT_EQ(Value::number(std::numeric_limits<float>::max())->num().get_unsigned_short(), 0);
  EXPECT_EQ(Value::number(std::numeric_limits<double>::max())->num().get_unsigned_short(), 0);
}

TEST(ValueNumber, floating_accessors_preserve_special_values)
{
  using Roo::Value;
  for (const auto& number : {Value::number(std::numeric_limits<float>::quiet_NaN()),
                             Value::number(std::numeric_limits<double>::quiet_NaN())})
  {
    EXPECT_TRUE(std::isnan(number->num().get_float()));
    EXPECT_TRUE(std::isnan(number->num().get_double()));
  }
  for (const auto& number : {Value::number(std::numeric_limits<float>::infinity()),
                             Value::number(-std::numeric_limits<float>::infinity()),
                             Value::number(std::numeric_limits<double>::infinity()),
                             Value::number(-std::numeric_limits<double>::infinity())})
  {
    EXPECT_TRUE(std::isinf(number->num().get_float()));
    EXPECT_TRUE(std::isinf(number->num().get_double()));
    EXPECT_EQ(std::signbit(number->num().get_float()),
              std::signbit(number->num().get_double()));
  }
}

TEST(ValueNumber, arithmetic_promotes_native_numeric_kinds)
{
  using Roo::Value;
  const auto left = {Value::number(6),
                     Value::number(6LL),
                     Value::number(6.0f),
                     Value::number(6.0)};
  const auto right = {Value::number(2),
                      Value::number(2LL),
                      Value::number(2.0f),
                      Value::number(2.0)};
  for (const auto& lhs : left)
  {
    for (const auto& rhs : right)
    {
      const auto& a = lhs->num();
      const auto& b = rhs->num();
      const auto kind = a.num_type > b.num_type ? a.num_type : b.num_type;
      SCOPED_TRACE(::testing::Message()
                   << static_cast<int>(a.num_type) << ", " << static_cast<int>(b.num_type));
      const auto sum = a + b;
      const auto difference = a - b;
      const auto product = a * b;
      const auto quotient = a / b;
      EXPECT_EQ(sum.num_type, kind);
      EXPECT_EQ(difference.num_type, kind);
      EXPECT_EQ(product.num_type, kind);
      EXPECT_EQ(quotient.num_type, kind);
      EXPECT_EQ(sum.get_double(), 8.0);
      EXPECT_EQ(difference.get_double(), 4.0);
      EXPECT_EQ(product.get_double(), 12.0);
      EXPECT_EQ(quotient.get_double(), 3.0);
    }
  }
  const auto third = Value::number(1)->num() / Value::number(3)->num();
  EXPECT_EQ(third.num_type, Value::NumberType::DOUBLE);
  EXPECT_EQ(third.double_value, 1.0 / 3.0);
}

TEST(ValueNumber, equality_does_not_narrow_payloads)
{
  using Roo::Value;
  EXPECT_EQ(*Value::number(42.0f), *Value::number(42.0));
  EXPECT_EQ(*Value::number(42), *Value::number(42.0));
  EXPECT_NE(*Value::number(1.0f), *Value::number(1.0000000001));
  EXPECT_NE(*Value::number(1.0000000001), *Value::number(1.0f));
  EXPECT_NE(*Value::number(9007199254740993LL), *Value::number(9007199254740992LL));
  EXPECT_NE(*Value::number(9007199254740993LL), *Value::number(9007199254740992.0));
  EXPECT_NE(*Value::number(0x1p63), *Value::number(std::numeric_limits<long long>::max()));
  const auto nan = Value::number(std::numeric_limits<double>::quiet_NaN());
  EXPECT_FALSE(*nan == *nan);
}

TEST(ValueNumber, whole_numbers_print_without_a_fractional_suffix)
{
  using Roo::Value;
  for (const auto& number :
       {Value::number(15), Value::number(15LL), Value::number(15.0f), Value::number(15.0)})
  {
    EXPECT_EQ(number->to_string(), "15");
  }
  EXPECT_EQ(Value::number(-15.0f)->to_string(), "-15");
  EXPECT_EQ(Value::number(-15.0)->to_string(), "-15");
  EXPECT_EQ(Value::number(0.0f)->to_string(), "0");
  EXPECT_EQ(Value::number(0.0)->to_string(), "0");
  EXPECT_EQ(Value::number(-0.0f)->to_string(), "-0");
  EXPECT_EQ(Value::number(-0.0)->to_string(), "-0");
}

TEST(ValueNumber, whole_floating_numbers_print_beyond_the_integer_range)
{
  using Roo::Value;
  EXPECT_EQ(Value::number(0x1p64f)->to_string(), "18446744073709551616");
  EXPECT_EQ(Value::number(0x1p64)->to_string(), "18446744073709551616");
  EXPECT_EQ(Value::number(-0x1p64)->to_string(), "-18446744073709551616");

  for (const auto& number : {Value::number(std::numeric_limits<float>::max()),
                             Value::number(std::numeric_limits<float>::lowest()),
                             Value::number(std::numeric_limits<double>::max()),
                             Value::number(std::numeric_limits<double>::lowest())})
  {
    const auto text = number->to_string();
    EXPECT_EQ(text.find_first_of(".eE"), std::string::npos);
    EXPECT_EQ(std::stod(text), number->f64());
  }
}

TEST(ValueNumber, trims_trailing_fractional_zeros)
{
  using Roo::Value;
  EXPECT_EQ(Value::number(15.2500f)->to_string(), "15.25");
  EXPECT_EQ(Value::number(15.2500)->to_string(), "15.25");
  EXPECT_EQ(Value::number(-0.37500f)->to_string(), "-0.375");
  EXPECT_EQ(Value::number(-0.37500)->to_string(), "-0.375");
  EXPECT_EQ(Value::number(1.0009765625f)->to_string(), "1.0009765625");
  EXPECT_EQ(Value::number(1.0009765625)->to_string(), "1.0009765625");
  EXPECT_EQ(Value::number(0.0009765625f)->to_string(), "0.0009765625");
  EXPECT_EQ(Value::number(0.0009765625)->to_string(), "0.0009765625");
}

TEST(ValueNumber, fractional_float_text_preserves_precision)
{
  for (float expected : {0.4f,
                         -0.4f,
                         1.0000001f,
                         std::nextafter(1.0f, 0.0f),
                         std::numeric_limits<float>::min(),
                         std::numeric_limits<float>::denorm_min(),
                         -std::numeric_limits<float>::denorm_min()})
  {
    const auto text = Roo::Value::number(expected)->to_string();
    SCOPED_TRACE(text);
    EXPECT_EQ(text.find_first_of("eE"), std::string::npos);
    EXPECT_NE(text.back(), '0');
    double parsed = 0;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), parsed);
    ASSERT_EQ(result.ec, std::errc{});
    EXPECT_EQ(result.ptr, text.data() + text.size());
    EXPECT_EQ(parsed, expected);
  }
}

TEST(ValueNumber, fractional_text_preserves_the_stored_value)
{
  using Roo::Value;
  EXPECT_EQ(Value::number(0.2f)->to_string(), "0.20000000298023223876953125");
  EXPECT_EQ(Value::number(0.2)->to_string(),
            "0.200000000000000011102230246251565404236316680908203125");
  EXPECT_EQ(Value::number(-0.2f)->to_string(), "-0.20000000298023223876953125");
  EXPECT_EQ(Value::number(-0.2)->to_string(),
            "-0.200000000000000011102230246251565404236316680908203125");

  for (float fraction :
       {0.2f, -0.4f, 18.4f, 23.4f, std::numeric_limits<float>::denorm_min()})
  {
    EXPECT_EQ(Value::number(fraction)->to_string(),
              Value::number(static_cast<double>(fraction))->to_string());
  }
}

TEST(ValueNumber, fractional_double_text_preserves_precision)
{
  for (double expected : {0.4,
                          -0.4,
                          1.0000000001,
                          std::nextafter(1.0, 0.0),
                          std::numeric_limits<double>::min(),
                          std::numeric_limits<double>::denorm_min(),
                          -std::numeric_limits<double>::denorm_min()})
  {
    const auto text = Roo::Value::number(expected)->to_string();
    SCOPED_TRACE(text);
    EXPECT_EQ(text.find_first_of("eE"), std::string::npos);
    EXPECT_NE(text.back(), '0');
    double parsed = 0;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), parsed);
    ASSERT_EQ(result.ec, std::errc{});
    EXPECT_EQ(result.ptr, text.data() + text.size());
    EXPECT_EQ(parsed, expected);
  }
}
