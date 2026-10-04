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

TEST_F(ApproxEqualsFunction, nested_collections)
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

TEST_F(ApproxEqualsFunction, accumulated_rounding)
{
  EXPECT_EQ(*runtime.eval(R"(
    (let [a 20.5
          b (/ 10 3.0)]
      (~= 50 (* (- a (- a b)) 15)))
  )"),
            *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval(R"(
    (~= {:samples [[50 50]]}
        {:samples [[50.00000762939453125 49.999996185302734375]]})
  )"),
            *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval(R"(
    (~= {:samples [[50 50]]}
        {:samples [[50.0001 49.999996185302734375]]})
  )"),
            *Roo::Constant::BOOL_FALSE);
}

TEST_F(ApproxEqualsFunction, mixed_precision_rounding)
{
  for (const char* form : {"(~= 2.4 2.4000000000000004)",
                           "(~= 2.4000000000000004 2.4)",
                           "(~= 2.4 (/ 12 5))",
                           "(~= 0.9114583333333334 (float 0.9114583333333334))",
                           "(~= 0.23809523809523808 (float 0.23809523809523808))",
                           "(~= {:offset {:x 18.4 :y 23.4}}"
                           "    {:offset {:x (/ 184 10) :y (/ 234 10)}})"})
  {
    SCOPED_TRACE(form);
    EXPECT_EQ(*runtime.eval(form), *Roo::Constant::BOOL_TRUE);
  }
  EXPECT_EQ(*runtime.eval("(= 2.4 2.4000000000000004)"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(*runtime.eval("(~= 2.4 2.40001)"), *Roo::Constant::BOOL_FALSE);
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
