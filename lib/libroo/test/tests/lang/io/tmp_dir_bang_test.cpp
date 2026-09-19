#include "runtime_fixture.h"
#include <gtest/gtest.h>

using TmpDirBang = RooTest::RuntimeTestFixture;

TEST_F(TmpDirBang, returns_runtime_tmp_dir)
{
  EXPECT_EQ(runtime.eval(R"((roo.io/tmp-dir!))")->to_string(), R"("/tmp")");
}
