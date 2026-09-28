#include "runtime_fixture.h"
#include <gtest/gtest.h>

using StrFunction = RooTest::RuntimeTestFixture;
TEST_F(StrFunction, concat_strings)
{
  // Given
  EXPECT_EQ(runtime.eval(R"((str "a" "b" "c"))")->to_string(), "\"abc\"");
  EXPECT_EQ(runtime.eval(R"((str 'a' 'b' 'c'))")->to_string(), "\"abc\"");
  EXPECT_EQ(runtime.eval(R"((str "a" 1 :rust))")->to_string(), "\"a1:rust\"");
  EXPECT_EQ(runtime.eval(R"((str [1 2 3]))")->to_string(), "\"[1 2 3]\"");
  EXPECT_EQ(runtime.eval(R"((str 'a' false {:a 1}))")->to_string(), R"("afalse{:a 1}")");
  EXPECT_EQ(runtime.eval(R"((str :key " " nil))")->to_string(), R"(":key nil")");
}

TEST_F(StrFunction, formats_whole_numbers_without_decimal_places)
{
  for (const char* expression :
       {"(str 15)", "(str 15.0)", "(str (float 15))", "(str (+ 10.5 4.5))"})
  {
    SCOPED_TRACE(expression);
    EXPECT_EQ(runtime.eval(expression)->str(), "15");
  }
}

TEST_F(StrFunction, collections_print_whole_floating_numbers_without_a_fractional_suffix)
{
  EXPECT_EQ(runtime.eval("(str {:x 15.0 :y (float 30) :w 100 :h 150})")->str(),
            "{:x 15 :y 30 :w 100 :h 150}");
  EXPECT_EQ(runtime.eval("(str [0.0 15.0 (float -15)])")->str(), "[0 15 -15]");
}

TEST_F(StrFunction, trims_trailing_fractional_zeros)
{
  EXPECT_EQ(runtime.eval("(str 15.2500)")->str(), "15.25");
  EXPECT_EQ(runtime.eval("(str (float 0.4000))")->str(), "0.4");
  EXPECT_EQ(runtime.eval("(str -1.0000000001)")->str(), "-1.0000000001");
  EXPECT_EQ(runtime.eval("(str 0.0000000001)")->str(), "0.0000000001");
}

TEST_F(StrFunction, formats_fractions_inside_collections)
{
  EXPECT_EQ(runtime.eval("(str {:x 0.5000 :y (float 0.4000) :z 0.0})")->str(),
            "{:x 0.5 :y 0.4 :z 0}");
  EXPECT_EQ(runtime.eval("(str [15.2500 -0.0000000001])")->str(), "[15.25 -0.0000000001]");
}
