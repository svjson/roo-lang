#include <limits>

#include <gtest/gtest.h>
#include <roo-package/application.h>

TEST(PackageApplication, uses_integer_results_as_process_exit_codes)
{
  EXPECT_EQ(Roo::Package::Application::exit_code(Roo::Value::number(0)), 0);
  EXPECT_EQ(Roo::Package::Application::exit_code(Roo::Value::number(7L)), 7);
  EXPECT_EQ(Roo::Package::Application::exit_code(Roo::Value::number(255)), 255);
}

TEST(PackageApplication, truncates_both_floating_kinds_toward_zero)
{
  for (const auto& result : {Roo::Value::number(1.0f),
                             Roo::Value::number(1.0),
                             Roo::Value::number(1.9f),
                             Roo::Value::number(1.9)})
  {
    EXPECT_EQ(Roo::Package::Application::exit_code(result), 1);
  }
  for (const auto& result : {Roo::Value::number(255.9f), Roo::Value::number(255.9)})
  {
    EXPECT_EQ(Roo::Package::Application::exit_code(result), 255);
  }
  for (const auto& result : {Roo::Value::number(-0.9f),
                             Roo::Value::number(-0.9),
                             Roo::Value::number(-0.0f),
                             Roo::Value::number(-0.0)})
  {
    EXPECT_EQ(Roo::Package::Application::exit_code(result), 0);
  }
}

TEST(PackageApplication, treats_nonnumeric_results_as_success)
{
  EXPECT_EQ(Roo::Package::Application::exit_code(nullptr), 0);
  EXPECT_EQ(Roo::Package::Application::exit_code(Roo::Constant::NIL), 0);
  EXPECT_EQ(Roo::Package::Application::exit_code(Roo::Value::string("result")), 0);
}

TEST(PackageApplication, defaults_to_zero_for_exit_codes_outside_the_process_range)
{
  for (const auto& result : {Roo::Value::number(-1),
                             Roo::Value::number(256),
                             Roo::Value::number(-1LL),
                             Roo::Value::number(256LL),
                             Roo::Value::number(-1.9f),
                             Roo::Value::number(-1.9),
                             Roo::Value::number(256.0f),
                             Roo::Value::number(256.0),
                             Roo::Value::number(std::numeric_limits<long long>::max()),
                             Roo::Value::number(std::numeric_limits<long long>::min()),
                             Roo::Value::number(std::numeric_limits<float>::max()),
                             Roo::Value::number(std::numeric_limits<double>::max())})
  {
    EXPECT_EQ(Roo::Package::Application::exit_code(result), 0);
  }
}

TEST(PackageApplication, defaults_to_zero_for_nonfinite_numbers)
{
  for (const auto& result : {Roo::Value::number(std::numeric_limits<float>::infinity()),
                             Roo::Value::number(-std::numeric_limits<float>::infinity()),
                             Roo::Value::number(std::numeric_limits<float>::quiet_NaN()),
                             Roo::Value::number(std::numeric_limits<double>::infinity()),
                             Roo::Value::number(-std::numeric_limits<double>::infinity()),
                             Roo::Value::number(std::numeric_limits<double>::quiet_NaN())})
  {
    EXPECT_EQ(Roo::Package::Application::exit_code(result), 0);
  }
}
