#include <exception>
#include <limits>
#include <string>

#include <roo/exception.h>
#include "runtime_fixture.h"
#include <gtest/gtest.h>

using WithRandomSeedForm = RooTest::RuntimeTestFixture;

TEST_F(WithRandomSeedForm, returns_deterministic_body_result)
{
  std::string first =
    runtime.eval("(with-random-seed 12 [(rnd 100) (rand-nth [:a :b :c])])")->to_string();
  std::string second =
    runtime.eval("(with-random-seed 12 [(rnd 100) (rand-nth [:a :b :c])])")->to_string();

  EXPECT_EQ(first, second);
}

TEST_F(WithRandomSeedForm, agrees_with_random_seed_for_full_width_seeds)
{
  for (const auto* seed : {"1790856361424", "-1790856361424", "4294968530",
                           "-9223372036854775808", "9223372036854775807",
                           "12.7", "-12.7", "1790856361424.75"})
  {
    SCOPED_TRACE(seed);
    runtime.eval(std::string("(random-seed! ") + seed + ")");
    const auto expected = runtime.eval("[(rnd 1000000) (rnd 1000000) (rnd 1000000)]");
    const auto state = runtime.get_random_state();
    const auto actual = runtime.eval(std::string("(with-random-seed ") + seed +
                                      " [(rnd 1000000) (rnd 1000000) (rnd 1000000)])");
    EXPECT_EQ(*actual, *expected);
    EXPECT_EQ(runtime.get_random_state(), state);
  }
}

TEST_F(WithRandomSeedForm, invalid_seed_leaves_random_state_unchanged)
{
  runtime.seed_random(1234);
  const auto state = runtime.get_random_state();
  runtime.get_current_namespace().store("seed", Roo::Value::number(0));
  for (const auto& seed : {Roo::Value::number(std::numeric_limits<double>::quiet_NaN()),
                           Roo::Value::number(std::numeric_limits<float>::infinity()),
                           Roo::Value::number(0x1p63)})
  {
    runtime.get_current_namespace().mutate("seed", seed);
    EXPECT_THROW(runtime.eval("(with-random-seed seed (rnd 1000))"), Roo::ArithmeticError);
    EXPECT_EQ(runtime.get_random_state(), state);
  }
}

TEST_F(WithRandomSeedForm, restores_previous_runtime_random_state)
{
  runtime.eval("(random-seed! 42)");
  int expected_first = runtime.eval("(rnd 1000)")->i32();
  int expected_after = runtime.eval("(rnd 1000)")->i32();

  runtime.eval("(random-seed! 42)");
  int actual_first = runtime.eval("(rnd 1000)")->i32();
  runtime.eval("(with-random-seed 1790856361424 (rnd 1000) (rnd 1000))");
  int actual_after = runtime.eval("(rnd 1000)")->i32();

  EXPECT_EQ(actual_first, expected_first);
  EXPECT_EQ(actual_after, expected_after);
}

TEST_F(WithRandomSeedForm, restores_previous_runtime_random_state_on_error)
{
  runtime.eval("(random-seed! 42)");
  int expected_first = runtime.eval("(rnd 1000)")->i32();
  int expected_after = runtime.eval("(rnd 1000)")->i32();

  runtime.eval("(random-seed! 42)");
  int actual_first = runtime.eval("(rnd 1000)")->i32();
  EXPECT_THROW(runtime.eval(R"((with-random-seed 1790856361424 (rnd 1000) (+ "bad" 1)))"),
               std::exception);
  int actual_after = runtime.eval("(rnd 1000)")->i32();

  EXPECT_EQ(actual_first, expected_first);
  EXPECT_EQ(actual_after, expected_after);
}
