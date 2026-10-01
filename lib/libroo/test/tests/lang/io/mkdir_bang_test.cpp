#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using MkDirBang = RooTest::RuntimeTestFixture;

TEST_F(MkDirBang, creates_a_directory_and_returns_its_resolved_path)
{
  fs.create_directory(fs.current_directory(), true);
  const auto path = runtime.eval(R"((roo.io/mkdir! "new"))")->str();
  EXPECT_EQ(path, "/fake/new");
  EXPECT_TRUE(fs.is_directory(path));
  EXPECT_EQ(runtime.eval(R"((roo.io/directory? "new"))")->to_string(), "true");
}

TEST_F(MkDirBang, rejects_non_string_arguments)
{
  EXPECT_THROW(runtime.eval("(roo.io/mkdir! nil)"), Roo::RooException);
  EXPECT_THROW(runtime.eval("(roo.io/mkdir! :directory)"), Roo::RooException);
  EXPECT_FALSE(fs.exists("."));
}

TEST_F(MkDirBang, requires_existing_parents)
{
  EXPECT_THROW(runtime.eval(R"((roo.io/mkdir! "parent/child"))"), Roo::IOException);
  EXPECT_FALSE(fs.exists("parent"));
}

TEST_F(MkDirBang, rejects_an_existing_directory)
{
  fs.create_directory(fs.current_directory(), true);
  runtime.eval(R"((roo.io/mkdir! "new"))");
  EXPECT_THROW(runtime.eval(R"((roo.io/mkdir! "new"))"), Roo::IOException);
  EXPECT_TRUE(fs.is_directory("new"));
}

TEST_F(MkDirBang, fails_without_filesystem_write_support)
{
  auto& bare = use_bare_runtime();
  EXPECT_THROW(bare.eval(R"((roo.io/mkdir! "new"))"), Roo::IOException);
}
