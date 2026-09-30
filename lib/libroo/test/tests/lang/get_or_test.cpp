#include <string>

#include <roo/exception.h>

#include "host/test_adapters/optional_native_adapters.h"
#include "runtime_fixture.h"
#include <gtest/gtest.h>

using GetOrFunction = RooTest::RuntimeTestFixture;

TEST_F(GetOrFunction, returns_fallback_for_missing_or_nil)
{
  EXPECT_EQ(runtime.eval("(get-or {} :key 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or {:key nil} :key 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or nil :key 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or 1 :key 5)")->i32(), 5);
}

TEST_F(GetOrFunction, preserves_non_nil_values)
{
  for (const char* value : {"false", "0", "\"\"", "[]", "{}", "42"})
  {
    SCOPED_TRACE(value);
    EXPECT_EQ(*runtime.eval(std::string("(get-or {:key ") + value + "} :key 5)"),
              *runtime.eval(value));
  }
}

TEST_F(GetOrFunction, accepts_any_fallback)
{
  for (const char* fallback : {"nil", "false", "0", "\"text\"", "[]", "{:key 1}"})
  {
    SCOPED_TRACE(fallback);
    EXPECT_EQ(*runtime.eval(std::string("(get-or {:key nil} :key ") + fallback + ")"),
              *runtime.eval(fallback));
  }
}

TEST_F(GetOrFunction, looks_up_dynamic_and_nil_keys)
{
  EXPECT_EQ(runtime.eval("(let [key :b] (get-or {:a 1 :b 2} key 5))")->i32(), 2);
  EXPECT_EQ(runtime.eval("(get-or {nil 2} nil 5)")->i32(), 2);
}

TEST_F(GetOrFunction, looks_up_vector_and_list_elements)
{
  EXPECT_EQ(runtime.eval("(get-or [nil 2] 0 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or [nil 2] 1 5)")->i32(), 2);
  EXPECT_EQ(runtime.eval("(get-or [nil 2] 2 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or [nil 2] -1 5)")->i32(), 5);
  runtime.get_current_namespace().store(
    "items",
    Roo::Value::list({Roo::Constant::NIL, Roo::Value::number(2)}));
  EXPECT_EQ(runtime.eval("(get-or items 0 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or items 1 5)")->i32(), 2);
}

TEST_F(GetOrFunction, looks_up_native_properties)
{
  const auto box = RooTest::Native::OptionalBoxAdapter::make_unique();
  runtime.get_current_namespace().store("box", box);
  EXPECT_EQ(runtime.eval("(get-or box :count 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-or box :missing 5)")->i32(), 5);
  box->adapter<RooTest::Native::OptionalBoxAdapter>().get_object().count = 2;
  EXPECT_EQ(runtime.eval("(get-or box :count 5)")->i32(), 2);
}

TEST_F(GetOrFunction, evaluates_arguments_once_including_unused_fallback)
{
  const auto result = runtime.eval(R"(
    (def calls 0)
    (defun counted [value] (set! [calls] (inc calls)) value)
    [(get-or (counted {:key 2}) (counted :key) (counted 5)) calls]
  )");
  EXPECT_EQ(*result, *runtime.eval("[2 3]"));
}

TEST_F(GetOrFunction, requires_three_arguments)
{
  EXPECT_THROW(runtime.eval("(get-or {})"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(get-or {} :key)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(get-or {} :key 5 6)"), Roo::NoMatchingSignatureException);
}
