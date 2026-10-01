#include <cmath>
#include <limits>
#include <string>
#include <utility>

#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using RandomSeedBangFunction = RooTest::RuntimeTestFixture;

TEST_F(RandomSeedBangFunction, restarts_runtime_random_sequence)
{
  runtime.eval("(random-seed! 1234)");
  std::string first =
    runtime.eval("[(rnd 1000) (rnd 1000) (rand-nth [0 1 2 3 4])]")->to_string();

  runtime.eval("(random-seed! 1234)");
  std::string second =
    runtime.eval("[(rnd 1000) (rnd 1000) (rand-nth [0 1 2 3 4])]")->to_string();

  EXPECT_EQ(first, second);
}

TEST_F(RandomSeedBangFunction, accepts_full_width_integer_seeds)
{
  for (const auto seed : {1790856361424LL, -1790856361424LL,
                          std::numeric_limits<long long>::min(),
                          std::numeric_limits<long long>::max()})
  {
    SCOPED_TRACE(seed);
    const auto expression = "(random-seed! " + std::to_string(seed) + ")";
    EXPECT_EQ(*runtime.eval(expression), *Roo::Value::number(seed));
    const auto first = runtime.eval("[(rnd 1000000) (rnd 1000000) (rnd 1000000)]");
    runtime.eval(expression);
    EXPECT_EQ(*runtime.eval("[(rnd 1000000) (rnd 1000000) (rnd 1000000)]"), *first);
  }
}

TEST_F(RandomSeedBangFunction, upper_seed_bits_change_the_sequence)
{
  runtime.eval("(random-seed! 1234)");
  const auto low = runtime.get_random_state();
  runtime.eval("(random-seed! 4294968530)");
  EXPECT_NE(runtime.get_random_state(), low);
}

TEST_F(RandomSeedBangFunction, known_seeds_produce_stable_sequences)
{
  const std::pair<long long, const char*> sequences[] = {
    {0, "[818388 265260 575834 753715]"},
    {1234, "[383955 814375 487109 427882]"},
    {1790856361424LL, "[742910 345519 737554 58340]"},
    {-1790856361424LL, "[796975 510439 474300 860536]"}};
  for (const auto& [seed, expected] : sequences)
  {
    SCOPED_TRACE(seed);
    runtime.eval("(random-seed! " + std::to_string(seed) + ")");
    EXPECT_EQ(runtime.eval("[(rnd 1000000) (rnd 1000000) (rnd 1000000) (rnd 1000000)]")
                ->to_string(),
              expected);
  }
}

TEST_F(RandomSeedBangFunction, numeric_kinds_share_seed_conversion)
{
  using Roo::Value;
  runtime.get_current_namespace().store("seed", Value::number(0));
  for (const auto& seed : {Value::number(12), Value::number(12LL),
                           Value::number(12.0f), Value::number(12.0),
                           Value::number(12.7f), Value::number(12.7),
                           Value::number(-12.7f), Value::number(-12.7),
                           Value::number(1790856361424.75)})
  {
    const long long integer = static_cast<long long>(seed->num().get_double());
    runtime.seed_random(integer);
    const auto expected = runtime.get_random_state();
    runtime.get_current_namespace().mutate("seed", seed);
    EXPECT_EQ(*runtime.eval("(random-seed! seed)"), *Value::number(integer));
    EXPECT_EQ(runtime.get_random_state(), expected);
  }
}

TEST_F(RandomSeedBangFunction, invalid_seeds_leave_random_state_unchanged)
{
  using Roo::Value;
  runtime.seed_random(1234);
  const auto state = runtime.get_random_state();
  runtime.get_current_namespace().store("seed", Value::number(0));
  for (const auto& seed : {Value::number(std::numeric_limits<float>::quiet_NaN()),
                           Value::number(std::numeric_limits<double>::quiet_NaN()),
                           Value::number(std::numeric_limits<float>::infinity()),
                           Value::number(-std::numeric_limits<double>::infinity()),
                           Value::number(0x1p63),
                           Value::number(std::nextafter(-0x1p63,
                                          -std::numeric_limits<double>::infinity()))})
  {
    runtime.get_current_namespace().mutate("seed", seed);
    EXPECT_THROW(runtime.eval("(random-seed! seed)"), Roo::ArithmeticError);
    EXPECT_EQ(runtime.get_random_state(), state);
  }
}
