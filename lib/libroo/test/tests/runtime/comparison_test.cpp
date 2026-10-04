#include <cmath>
#include <limits>
#include <vector>

#include <roo/form.h>
#include <roo/host/std_adapter.h>
#include <roo/runtime/comparison.h>

#include <gtest/gtest.h>

using Roo::approx_equal;
using Roo::Value;

TEST(Comparison, numeric_kinds)
{
  const Roo::sptr_val_v numbers = {Value::number(2),
                                   Value::number(2LL),
                                   Value::number(2.0f),
                                   Value::number(2.0)};
  for (const auto& a : numbers)
  {
    for (const auto& b : numbers)
    {
      EXPECT_TRUE(approx_equal(*a, *b));
    }
    EXPECT_TRUE(approx_equal(*a, *Value::number(2.00000001)));
    EXPECT_TRUE(approx_equal(*Value::number(2.00000001), *a));
    EXPECT_FALSE(approx_equal(*a, *Value::number(2.001)));
  }
  EXPECT_TRUE(approx_equal(*Value::number(0.4f), *Value::number(0.4)));
  EXPECT_TRUE(approx_equal(*Value::number(0.4), *Value::number(0.4f)));
}

TEST(Comparison, integers_remain_exact)
{
  EXPECT_FALSE(
    approx_equal(*Value::number(1000000000000LL), *Value::number(1000000000001LL)));
  EXPECT_FALSE(
    approx_equal(*Value::number(9007199254740992LL), *Value::number(9007199254740993LL)));
  EXPECT_FALSE(approx_equal(*Value::number(std::numeric_limits<long long>::max()),
                            *Value::number(std::numeric_limits<long long>::max() - 1)));
  EXPECT_FALSE(approx_equal(*Value::number(1), *Value::number(2LL)));
}

TEST(Comparison, mixed_precision_rounding)
{
  for (double decimal : {2.4, 18.4, 23.4, 0.9114583333333334, 0.23809523809523808,
                         1e-20, 1e20, -2.4, -18.4, -1e20})
  {
    SCOPED_TRACE(decimal);
    const auto single = Value::number(static_cast<float>(decimal));
    const auto precise = Value::number(decimal);
    EXPECT_TRUE(approx_equal(*single, *precise));
    EXPECT_TRUE(approx_equal(*precise, *single));
  }
  EXPECT_TRUE(approx_equal(*Value::number(2.4f), *Value::number(2.4000000000000004)));
}

TEST(Comparison, tolerance_is_independent_of_floating_storage)
{
  for (float rounded : {50.00000762939453125f, 49.999996185302734375f})
  {
    for (const auto& a :
         {Value::number(50), Value::number(50LL), Value::number(50.0f), Value::number(50.0)})
    {
      for (const auto& b :
           {Value::number(rounded), Value::number(static_cast<double>(rounded))})
      {
        EXPECT_TRUE(approx_equal(*a, *b));
        EXPECT_TRUE(approx_equal(*b, *a));
        EXPECT_FALSE(*a == *b);
      }
    }
  }
}

TEST(Comparison, relative_tolerance_boundary)
{
  const double inside = 1.0 - 4.0 * std::numeric_limits<float>::epsilon();
  for (double sign : {1.0, -1.0})
  {
    for (const auto& a : {Value::number(static_cast<float>(sign)), Value::number(sign)})
    {
      for (const auto& b :
           {Value::number(static_cast<float>(sign * inside)), Value::number(sign * inside)})
      {
        EXPECT_TRUE(approx_equal(*a, *b));
        EXPECT_TRUE(approx_equal(*b, *a));
      }
      const auto outside = Value::number(sign * std::nextafter(inside, 0.0));
      EXPECT_FALSE(approx_equal(*a, *outside));
      EXPECT_FALSE(approx_equal(*outside, *a));
    }
  }
}

TEST(Comparison, rejects_larger_float_differences)
{
  for (float number : {1.0f, 2.4f, 18.4f, 1e20f, -1.0f, -2.4f, -1e20f})
  {
    SCOPED_TRACE(number);
    float distinct = number;
    for (int i = 0; i < 16; ++i)
    {
      distinct = std::nextafter(distinct, std::numeric_limits<float>::infinity());
    }
    const auto a = Value::number(number);
    for (const auto& b : {Value::number(distinct), Value::number(static_cast<double>(distinct))})
    {
      EXPECT_FALSE(approx_equal(*a, *b));
      EXPECT_FALSE(approx_equal(*b, *a));
    }
  }
  EXPECT_FALSE(approx_equal(*Value::number(2.5f), *Value::number(2.49993)));
}

TEST(Comparison, tolerance_near_zero)
{
  const double tolerance = std::sqrt(std::numeric_limits<double>::epsilon());
  for (double residual :
       {1e-12, -1e-12, tolerance, -tolerance, std::numeric_limits<double>::denorm_min()})
  {
    EXPECT_TRUE(approx_equal(*Value::number(0), *Value::number(residual)));
    EXPECT_TRUE(approx_equal(*Value::number(residual), *Value::number(0)));
  }
  EXPECT_FALSE(
    approx_equal(*Value::number(0), *Value::number(std::nextafter(tolerance, 1.0))));
  EXPECT_FALSE(
    approx_equal(*Value::number(0.0f), *Value::number(std::nextafter(tolerance, 1.0))));
  EXPECT_TRUE(approx_equal(*Value::number(-0.0), *Value::number(0.0f)));
  EXPECT_TRUE(approx_equal(*Value::number(-1e-12), *Value::number(1e-12)));
  EXPECT_FALSE(approx_equal(*Value::number(-tolerance), *Value::number(tolerance)));
}

TEST(Comparison, tolerance_scales_with_magnitude)
{
  for (double magnitude : {1.0, 2.5, 1e12, 1e300, -1.0, -2.5, -1e12, -1e300})
  {
    SCOPED_TRACE(magnitude);
    const auto a = Value::number(magnitude);
    const auto near = Value::number(magnitude * (1.0 + 2e-7));
    const auto far = Value::number(magnitude * (1.0 + 1e-6));
    EXPECT_TRUE(approx_equal(*a, *near));
    EXPECT_TRUE(approx_equal(*near, *a));
    EXPECT_FALSE(approx_equal(*a, *far));
    EXPECT_FALSE(approx_equal(*far, *a));
  }
  EXPECT_TRUE(approx_equal(*Value::number(2.5), *Value::number(2.499999989723337)));
  EXPECT_FALSE(approx_equal(*Value::number(2.5), *Value::number(2.49993)));
}

TEST(Comparison, nonfinite_numbers)
{
  const auto inf = Value::number(std::numeric_limits<double>::infinity());
  const auto negative_inf = Value::number(-std::numeric_limits<double>::infinity());
  const auto nan = Value::number(std::numeric_limits<double>::quiet_NaN());
  const auto largest = Value::number(std::numeric_limits<double>::max());
  EXPECT_TRUE(approx_equal(*inf, *inf));
  EXPECT_TRUE(approx_equal(*negative_inf, *negative_inf));
  EXPECT_FALSE(approx_equal(*inf, *negative_inf));
  EXPECT_FALSE(approx_equal(*inf, *largest));
  EXPECT_FALSE(approx_equal(*largest, *inf));
  EXPECT_FALSE(approx_equal(*nan, *nan));
  EXPECT_FALSE(approx_equal(*nan, *inf));
  EXPECT_FALSE(approx_equal(*Value::number(0), *nan));
  EXPECT_FALSE(approx_equal(*largest, *Value::number(-std::numeric_limits<double>::max())));
  EXPECT_TRUE(
    approx_equal(*largest,
                 *Value::number(std::nextafter(std::numeric_limits<double>::max(), 0.0))));
}

TEST(Comparison, nested_collections)
{
  const auto a = Value::vector({Value::map(
    {Value::keyword("position"), Value::list({Value::number(2.5), Value::number(0)})})});
  const auto b = Value::vector(
    {Value::map({Value::keyword("position"),
                 Value::list({Value::number(2.499999989723337), Value::number(1e-12)})})});
  EXPECT_TRUE(approx_equal(*a, *b));
  EXPECT_TRUE(approx_equal(*b, *a));
  EXPECT_FALSE(*a == *b);
  EXPECT_FALSE(
    approx_equal(*Value::vector({Value::number(2.5)}), *Value::list({Value::number(2.5)})));
  EXPECT_FALSE(approx_equal(*Value::vector({Value::number(2.5)}), *Value::vector({})));
}

TEST(Comparison, map_keys_remain_exact_and_ordered)
{
  const auto a = Value::map({Value::number(2.5), Value::number(1.0)});
  const auto b = Value::map({Value::number(2.499999989723337), Value::number(1.0)});
  EXPECT_FALSE(approx_equal(*a, *b));
  const auto c = Value::map(
    {Value::keyword("x"), Value::number(1.0), Value::keyword("y"), Value::number(2.0)});
  const auto d = Value::map(
    {Value::keyword("y"), Value::number(2.0), Value::keyword("x"), Value::number(1.0)});
  EXPECT_FALSE(approx_equal(*c, *d));
}

TEST(Comparison, shared_nan_is_not_equal)
{
  const auto nan = Value::number(std::numeric_limits<double>::quiet_NaN());
  const auto shared = Value::vector({Value::list({nan})});
  EXPECT_FALSE(approx_equal(*shared, *shared));
  EXPECT_FALSE(approx_equal(*Value::map({Value::keyword("x"), shared}),
                            *Value::map({Value::keyword("x"), shared})));
}

TEST(Comparison, stops_at_first_mismatch)
{
  // Legacy AST objects do not support equality. Reaching this tail would throw.
  const auto tail = Value::object(Roo::AST::Number::make(1));
  const auto a = Value::vector({Value::number(1), tail});
  const auto b = Value::vector({Value::number(2), Value::object(Roo::AST::Number::make(1))});
  EXPECT_FALSE(approx_equal(*a, *b));
  EXPECT_FALSE(approx_equal(*a, *Value::vector({tail})));
}

TEST(Comparison, native_objects_retain_their_equality_contract)
{
  std::vector<double> numbers = {2.5};
  const auto native = Roo::NativeStdVectorAdapter<double>::make_ref(numbers);
  const auto exact = Value::vector({Value::number(2.5)});
  const auto near = Value::vector({Value::number(2.499999989723337)});
  EXPECT_TRUE(approx_equal(*native, *exact));
  EXPECT_TRUE(approx_equal(*exact, *native));
  EXPECT_FALSE(approx_equal(*native, *near));
  EXPECT_FALSE(approx_equal(*near, *native));
  EXPECT_TRUE(approx_equal(*Value::vector({native}), *Value::vector({exact})));
}
