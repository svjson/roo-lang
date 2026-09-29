#include "runtime_fixture.h"
#include <gtest/gtest.h>

using FloatPredicateFunction = RooTest::RuntimeTestFixture;

TEST_F(FloatPredicateFunction, accepts_single_precision_numbers)
{
  EXPECT_EQ(*runtime.eval("(float? 0.4 1.0 2.5)"), *Roo::Constant::BOOL_TRUE);
  EXPECT_EQ(*runtime.eval("(float? (float 0) (float 1.5) (float -2))"),
            *Roo::Constant::BOOL_TRUE);
}

TEST_F(FloatPredicateFunction, rejects_other_representations)
{
  EXPECT_EQ(*runtime.eval("(float? 1.0 2)"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(*runtime.eval(R"((float? 1.0 "2.0"))"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(*runtime.eval("(float? 1.0000000001)"), *Roo::Constant::BOOL_FALSE);
  EXPECT_EQ(*runtime.eval("(float? nil)"), *Roo::Constant::BOOL_FALSE);
}
