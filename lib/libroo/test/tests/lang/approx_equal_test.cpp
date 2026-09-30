#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using ApproxEqualsFunction = RooTest::RuntimeTestFixture;

TEST_F(ApproxEqualsFunction, floating_point_tolerance)
{
  EXPECT_EQ(*runtime.eval("(~= 2.5 2.499999989723337)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(~= 0 0.000000000001)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(~= 2.5 2.49993)"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(*runtime.eval("(= 2.5 2.499999989723337)"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(*runtime.eval("(= 0 0.000000000001)"), *Roo::Constant::BOOL_FALSE);
}

TEST_F(ApproxEqualsFunction, nested_transform_scales)
{
  EXPECT_EQ(*runtime.eval(R"(
    (~= [[2.5 2.5] [2.5 2.5] [2.5 2.5] [2.5 2.5]]
        [[2.499999989723337 2.499999989723337]
         [2.499999989723337 2.499999989723337]
         [2.499999989723337 2.499999989723337]
         [2.499999989723337 2.499999989723337]])
  )"),
            *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(
    *runtime.eval("(~= {:point [2.5 0]} {:point [2.499999989723337 0.000000000001]})"),
    *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(~= '(2.5 0) '(2.499999989723337 0.000000000001))"),
            *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(~= [[2.5 2.5]] [[2.499999989723337 3]])"),
            *Roo::Constant::BOOL_FALSE);
}

TEST_F(ApproxEqualsFunction, ordinary_values)
{
  for (const char* form : {"(~= nil nil)",
                           "(~= false false)",
                           "(~= \"same\" \"same\")",
                           "(~= :x :x)",
                           "(~= 'x 'x)",
                           "(~= 'a' 'a')",
                           "(~= [] [])",
                           "(~= {} {})"})
  {
    SCOPED_TRACE(form);
    EXPECT_EQ(*runtime.eval(form), *Roo::Constant::BOOL_TRUE);
  }
  for (const char* form : {"(~= nil false)",
                           "(~= 0 false)",
                           "(~= \"a\" \"b\")",
                           "(~= :x 'x)",
                           "(~= [1] '(1))",
                           "(~= [] {})",
                           "(~= [1 2] [2 1])",
                           "(~= {:x 1} {:y 1})"})
  {
    SCOPED_TRACE(form);
    EXPECT_EQ(*runtime.eval(form), *Roo::Constant::BOOL_FALSE);
  }
}

TEST_F(ApproxEqualsFunction, function_identity)
{
  runtime.eval("(def f (fn [] nil))");
  EXPECT_EQ(*runtime.eval("(~= f f)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(~= f (fn [] nil))"), *Roo::Constant::BOOL_FALSE);
}

TEST_F(ApproxEqualsFunction, callable_and_qualified)
{
  EXPECT_EQ(*runtime.eval("(roo/~= 0 0.000000000001)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(let [compare ~=] (compare 2.5 2.499999989723337))"),
            *Roo::Constant::BOOL_TRUE);
}

TEST_F(ApproxEqualsFunction, requires_two_arguments)
{
  EXPECT_THROW(runtime.eval("(~=)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(~= 1)"), Roo::NoMatchingSignatureException);
  EXPECT_THROW(runtime.eval("(~= 1 1 1)"), Roo::NoMatchingSignatureException);
}
