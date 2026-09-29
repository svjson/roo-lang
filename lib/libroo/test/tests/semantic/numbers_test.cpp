
#include <string>

#include <roo/runtime/value.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using Semantic_NumberTypes = RooTest::RuntimeTestFixture;

TEST_F(Semantic_NumberTypes, decimal_literals_choose_precision)
{
  runtime.get_current_namespace().store("double-fraction", Roo::Value::number(0.4));
  EXPECT_EQ(runtime.eval("0.4")->num().num_type, Roo::Value::NumberType::FLOAT);
  EXPECT_EQ(runtime.eval("0.4")->f32(), 0.4f);
  EXPECT_EQ(runtime.eval("1.0000000001")->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(runtime.eval("1.0000000001")->f64(), 1.0000000001);
  EXPECT_EQ(runtime.eval("(eval 0.4)")->num().num_type, Roo::Value::NumberType::FLOAT);
  EXPECT_EQ(runtime.eval("(= 0.4 (float 0.4))"), Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(runtime.eval("(= (float 0.4) 0.4000)"), Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(runtime.eval("(= {:x 0.4} {:x (float 0.4)})"), Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(runtime.eval("(= 1.0000000001 (float 1.0000000001))"),
            Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(runtime.eval("(= double-fraction 0.4)"), Roo::Constant::BOOL_FALSE);
}

TEST_F(Semantic_NumberTypes, zero_compares_equal_across_numeric_kinds_and_signs)
{
  runtime.get_current_namespace().store("long-zero", Roo::Value::number(0LL));
  runtime.get_current_namespace().store("double-zero", Roo::Value::number(0.0));
  runtime.get_current_namespace().store("negative-double-zero", Roo::Value::number(-0.0));
  const char* zeros[] = {"0",
                         "long-zero",
                         "double-zero",
                         "negative-double-zero",
                         "0.0",
                         "-0.0",
                         "(float 0)",
                         "(float -0.0)"};

  for (const char* left : zeros)
  {
    for (const char* right : zeros)
    {
      const std::string expression = std::string("(= ") + left + " " + right + ")";
      SCOPED_TRACE(expression);
      EXPECT_EQ(runtime.eval(expression), Roo::Constant::BOOL_TRUE);
    }
  }
}

TEST_F(Semantic_NumberTypes, exact_whole_numbers_compare_equal_across_numeric_kinds)
{
  runtime.get_current_namespace().store("long-positive", Roo::Value::number(42LL));
  runtime.get_current_namespace().store("long-negative", Roo::Value::number(-42LL));
  runtime.get_current_namespace().store("double-positive", Roo::Value::number(42.0));
  runtime.get_current_namespace().store("double-negative", Roo::Value::number(-42.0));
  const char* representations[][5] = {
    {"42", "long-positive", "double-positive", "42.0", "(float 42)"},
    {"-42", "long-negative", "double-negative", "-42.0", "(float -42)"},
  };

  for (const auto& equivalents : representations)
  {
    for (const char* left : equivalents)
    {
      for (const char* right : equivalents)
      {
        const std::string expression = std::string("(= ") + left + " " + right + ")";
        SCOPED_TRACE(expression);
        EXPECT_EQ(runtime.eval(expression), Roo::Constant::BOOL_TRUE);
      }
    }
  }
}

TEST_F(Semantic_NumberTypes, numeric_equality_is_preserved_inside_collections)
{
  const char* expressions[] = {
    "(= {:x 0.5 :y 0.4 :z 0} {:x 0.5 :y 0.4 :z 0.0})",
    "(= {:x 0.5 :y 0.4 :z 0.0} {:x 0.5 :y 0.4 :z 0})",
    "(= [0 42 -42] [(float -0.0) 42.0 (float -42)])",
    "(= [(float -0.0) 42.0 (float -42)] [0 42 -42])",
    "(= '(0 42) '(0.0 42.0))",
    "(= '(0.0 42.0) '(0 42))",
    "(= {:points [{:z 0}]} {:points [{:z (float -0.0)}]})",
    "(= {:points [{:z (float -0.0)}]} {:points [{:z 0}]})",
  };

  for (const char* expression : expressions)
  {
    SCOPED_TRACE(expression);
    EXPECT_EQ(runtime.eval(expression), Roo::Constant::BOOL_TRUE);
  }
}

TEST_F(Semantic_NumberTypes, decimal_literals_preserve_double_precision)
{
  EXPECT_EQ(runtime.eval("1.0000000001")->f64(), 1.0000000001);
  EXPECT_EQ(runtime.eval("-1.0000000001")->f64(), -1.0000000001);
  EXPECT_EQ(runtime.eval("(+ 1.0000000001 1)")->f64(), 2.0000000001);
  EXPECT_EQ(runtime.eval("(nth [1.0000000001] 0)")->f64(), 1.0000000001);
  EXPECT_EQ(runtime.eval("(:x {:x 1.0000000001})")->f64(), 1.0000000001);
}

TEST_F(Semantic_NumberTypes, evaluation_preserves_precision_through_ast_conversion)
{
  EXPECT_EQ(runtime.eval("(eval 1.0000000001)")->f64(), 1.0000000001);
  EXPECT_EQ(runtime.eval("(eval (/ 1 3))")->f64(), 1.0 / 3.0);
}

TEST_F(Semantic_NumberTypes, single_and_double_precision_remain_distinct)
{
  using Roo::Value;
  EXPECT_EQ(runtime.eval("1.0000000001")->num().num_type, Value::NumberType::DOUBLE);
  EXPECT_EQ(runtime.eval("(float 1.0)")->num().num_type, Value::NumberType::FLOAT);
  EXPECT_EQ(runtime.eval("(+ (float 1.0) 2)")->num().num_type, Value::NumberType::FLOAT);
  const auto mixed = runtime.eval("(+ (float 1.0) 1.0000000001)");
  EXPECT_EQ(mixed->num().num_type, Value::NumberType::DOUBLE);
  EXPECT_EQ(mixed->f64(), 2.0000000001);
  EXPECT_EQ(runtime.eval("(/ (float 1) (float 3))")->f32(), 1.0f / 3.0f);
  EXPECT_EQ(runtime.eval("(eval (float 1.25))")->num().num_type, Value::NumberType::FLOAT);
  EXPECT_EQ(runtime.eval("(eval 1.25)")->num().num_type, Value::NumberType::FLOAT);
}

TEST_F(Semantic_NumberTypes, comparisons_preserve_double_precision)
{
  EXPECT_EQ(runtime.eval("(= 1.0 1.0000000001)"), Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(runtime.eval("(< 1.0 1.0000000001)"), Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(runtime.eval("(<= 1.0000000001 1.0)"), Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(runtime.eval("(> 1.0000000001 1.0)"), Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(runtime.eval("(>= 1.0 1.0000000001)"), Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(runtime.eval("(between? 1.0000000001 1.0 1.0000000002)"),
            Roo::Constant::BOOL_TRUE);
}
/*
 * ======================================================================
 * Number type semantics
 *
 * Integer inputs to arithmetic operators must produce integer outputs,
 * not silently downgrade to float. Float has only ~7 significant decimal
 * digits; using it for integer arithmetic loses precision for values
 * above 2^24 (16 777 216).
 * ======================================================================
 */

// Extract the Number struct from a result value.
static const Roo::Value::Number& num_of(const Roo::sptr_val& v)
{
  return std::get<const Roo::Value::Number>(v->value);
}

// -----------------------------------------------------------------------
// + preserves integer type
// -----------------------------------------------------------------------

TEST_F(Semantic_NumberTypes, plus_int_int_produces_int)
{
  auto result = runtime.eval("(+ 3 4)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::INT);
  EXPECT_EQ(result->i64(), 7);
}

// float can only represent ~7 significant digits exactly.
// (+ 100000001 100000001) must return 200000002, not 200000000.
TEST_F(Semantic_NumberTypes, plus_preserves_precision_beyond_float_range)
{
  auto result = runtime.eval("(+ 100000001 100000001)");

  EXPECT_EQ(result->i64(), 200000002);
}

TEST_F(Semantic_NumberTypes, plus_int_double_produces_double)
{
  runtime.get_current_namespace().store("double-input", Roo::Value::number(1.5));
  auto result = runtime.eval("(+ 1 double-input)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(result->f64(), 2.5);
}

TEST_F(Semantic_NumberTypes, plus_double_double_produces_double)
{
  runtime.get_current_namespace().store("left", Roo::Value::number(1.5));
  runtime.get_current_namespace().store("right", Roo::Value::number(2.5));
  auto result = runtime.eval("(+ left right)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(result->f64(), 4.0);
}

// -----------------------------------------------------------------------
// - preserves integer type
// -----------------------------------------------------------------------

TEST_F(Semantic_NumberTypes, minus_int_int_produces_int)
{
  auto result = runtime.eval("(- 10 3)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::INT);
  EXPECT_EQ(result->i64(), 7);
}

TEST_F(Semantic_NumberTypes, minus_preserves_precision_beyond_float_range)
{
  auto result = runtime.eval("(- 100000002 1)");

  EXPECT_EQ(result->i64(), 100000001);
}

// -----------------------------------------------------------------------
// / preserves integer type for exact division
// -----------------------------------------------------------------------

TEST_F(Semantic_NumberTypes, divide_exact_int_int_produces_int)
{
  auto result = runtime.eval("(/ 10 2)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::INT);
  EXPECT_EQ(result->i64(), 5);
}

TEST_F(Semantic_NumberTypes, divide_inexact_int_int_produces_double)
{
  auto result = runtime.eval("(/ 10 3)");

  // 10/3 is not a whole number, result must be double
  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::DOUBLE);
}

// -----------------------------------------------------------------------
// Multi-argument + stays integer if all args are integers
// -----------------------------------------------------------------------

TEST_F(Semantic_NumberTypes, plus_multiple_ints_stays_int)
{
  auto result = runtime.eval("(+ 1 2 3 4)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::INT);
  EXPECT_EQ(result->i64(), 10);
}

TEST_F(Semantic_NumberTypes, plus_multiple_with_one_double_becomes_double)
{
  runtime.get_current_namespace().store("double-input", Roo::Value::number(0.5));
  auto result = runtime.eval("(+ 1 2 double-input 4)");

  EXPECT_EQ(num_of(result).num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(result->f64(), 7.5);
}
