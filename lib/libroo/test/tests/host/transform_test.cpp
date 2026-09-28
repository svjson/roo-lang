#include <roo/host/transform.h>

#include <gtest/gtest.h>

TEST(HostTransform, floating_native_types_preserve_their_runtime_kind)
{
  const auto single = Roo::rtval_from(1.0000001f);
  const auto wide = Roo::rtval_from(1.0000000001);
  EXPECT_EQ(single->num().num_type, Roo::Value::NumberType::FLOAT);
  EXPECT_EQ(wide->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_EQ(Roo::rtval_to<float>(single), 1.0000001f);
  EXPECT_EQ(Roo::rtval_to<double>(wide), 1.0000000001);
  EXPECT_TRUE(Roo::rtval_matches(single, 1.0000001f));
  EXPECT_TRUE(Roo::rtval_matches(wide, 1.0000000001));
  EXPECT_FALSE(Roo::rtval_matches(single, 1.0000001));
  EXPECT_FALSE(Roo::rtval_matches(wide, 1.0f));
}
