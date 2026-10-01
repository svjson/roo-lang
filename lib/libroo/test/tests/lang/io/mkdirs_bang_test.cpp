#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using MkDirsBang = RooTest::RuntimeTestFixture;

TEST_F(MkDirsBang, creates_missing_parents_and_returns_the_resolved_path)
{
  const auto path = runtime.eval(R"((roo.io/mkdirs! "parent/nested/child"))")->str();
  EXPECT_EQ(path, "/fake/parent/nested/child");
  EXPECT_TRUE(fs.is_directory("parent"));
  EXPECT_TRUE(fs.is_directory("parent/nested"));
  EXPECT_TRUE(fs.is_directory(path));
  EXPECT_TRUE(fs.list_directory(path).empty());
}

TEST_F(MkDirsBang, reuses_existing_parents)
{
  fs.create_directory("parent", true);
  fs.add_file("parent/keep", "preserved");
  const auto path = runtime.eval(R"((roo.io/mkdirs! "parent/child"))")->str();
  EXPECT_TRUE(fs.is_directory(path));
  EXPECT_EQ(fs.read("parent/keep"), "preserved");
}

TEST_F(MkDirsBang, rejects_an_existing_target)
{
  fs.add_file("parent/child/keep", "preserved");
  EXPECT_THROW(runtime.eval(R"((roo.io/mkdirs! "parent/child"))"), Roo::IOException);
  EXPECT_EQ(fs.read("parent/child/keep"), "preserved");
}

TEST_F(MkDirsBang, rejects_non_string_arguments)
{
  EXPECT_THROW(runtime.eval("(roo.io/mkdirs! nil)"), Roo::RooException);
  EXPECT_THROW(runtime.eval("(roo.io/mkdirs! :directory)"), Roo::RooException);
  EXPECT_FALSE(fs.exists("/"));
}

TEST_F(MkDirsBang, fails_without_filesystem_write_support)
{
  auto& bare = use_bare_runtime();
  EXPECT_THROW(bare.eval(R"((roo.io/mkdirs! "parent/child"))"), Roo::IOException);
}
