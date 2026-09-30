#include <string>

#include <roo/exception.h>

#include "host/test_adapters/optional_native_adapters.h"
#include "runtime_fixture.h"
#include <gtest/gtest.h>

using GetInOrFunction = RooTest::RuntimeTestFixture;

TEST_F(GetInOrFunction, returns_fallback_for_missing_or_nil)
{
  EXPECT_EQ(runtime.eval("(get-in-or {} [:a :b] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or {:a {}} [:a :b] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or {:a nil} [:a :b] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or {:a {:b nil}} [:a :b] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or {:a 1} [:a :b] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or nil [:a] 5)")->i32(), 5);
}

TEST_F(GetInOrFunction, preserves_non_nil_values)
{
  for (const char* value : {"false", "0", "\"\"", "[]", "{}", "42"})
  {
    SCOPED_TRACE(value);
    EXPECT_EQ(*runtime.eval(std::string("(get-in-or {:a {:b ") + value + "}} [:a :b] 5)"),
              *runtime.eval(value));
  }
}

TEST_F(GetInOrFunction, accepts_any_fallback)
{
  for (const char* fallback : {"nil", "false", "0", "\"text\"", "[]", "{:key 1}"})
  {
    SCOPED_TRACE(fallback);
    EXPECT_EQ(*runtime.eval(std::string("(get-in-or {:a nil} [:a] ") + fallback + ")"),
              *runtime.eval(fallback));
  }
}

TEST_F(GetInOrFunction, empty_path_selects_the_target)
{
  EXPECT_EQ(*runtime.eval("(get-in-or {:key 2} [] 5)"), *runtime.eval("{:key 2}"));
  EXPECT_EQ(*runtime.eval("(get-in-or false [] 5)"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(runtime.eval("(get-in-or nil [] 5)")->i32(), 5);
}

TEST_F(GetInOrFunction, traverses_maps_vectors_and_lists)
{
  EXPECT_EQ(runtime.eval("(get-in-or {:items [{:key 2}]} [:items 0 :key] 5)")->i32(), 2);
  EXPECT_EQ(runtime.eval("(get-in-or {:items [nil]} [:items 0] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or {:items []} [:items 0] 5)")->i32(), 5);
  runtime.get_current_namespace().store(
    "items",
    Roo::Value::list({Roo::Value::list({Roo::Constant::NIL, Roo::Value::number(2)})}));
  EXPECT_EQ(runtime.eval("(get-in-or items [0 0] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or items [0 1] 5)")->i32(), 2);
}

TEST_F(GetInOrFunction, traverses_native_properties)
{
  const auto box = RooTest::Native::OptionalBoxAdapter::make_unique();
  runtime.get_current_namespace().store("box", box);
  EXPECT_EQ(runtime.eval("(get-in-or {:box box} [:box :count] 5)")->i32(), 5);
  EXPECT_EQ(runtime.eval("(get-in-or {:box box} [:box :missing] 5)")->i32(), 5);
  box->adapter<RooTest::Native::OptionalBoxAdapter>().get_object().count = 2;
  EXPECT_EQ(runtime.eval("(get-in-or {:box box} [:box :count] 5)")->i32(), 2);
}

TEST_F(GetInOrFunction, evaluates_arguments_once_including_unused_fallback)
{
  const auto result = runtime.eval(R"(
    (def calls 0)
    (defun counted [value] (set! [calls] (inc calls)) value)
    [(get-in-or (counted {:key 2}) (counted [:key]) (counted 5)) calls]
  )");
  EXPECT_EQ(*result, *runtime.eval("[2 3]"));
}

TEST_F(GetInOrFunction, requires_three_arguments_and_a_vector_path)
{
  EXPECT_THROW(runtime.eval("(get-in-or {})"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(get-in-or {} [:key])"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(get-in-or {} [:key] 5 6)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(get-in-or {} :key 5)"), Roo::NoMatchingSignatureException);
}
