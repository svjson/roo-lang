#include <roo/exception.h>

#include "runtime_fixture.h"
#include <gtest/gtest.h>

using MathNamespace = RooTest::RuntimeTestFixture;

TEST_F(MathNamespace, can_be_required_with_alias_without_file_system)
{
  auto& bare_runtime = use_bare_runtime();

  const auto result = bare_runtime.eval(R"(
    (ns my-app.core (:require [roo.math :as math]))
    (+ (math/sin 0) (math/cos 0))
  )");

  EXPECT_DOUBLE_EQ(result->f64(), 1.0);
}

TEST_F(MathNamespace, cannot_be_modified_from_roo)
{
  EXPECT_THROW(runtime.eval("(ns roo.math) (def x 1)"), Roo::NamespaceException);
}

TEST_F(MathNamespace, trigonometry_is_not_in_the_root_namespace)
{
  const auto root = Roo::make_language_namespace();

  EXPECT_FALSE(root.has("sin"));
  EXPECT_FALSE(root.has("cos"));
  EXPECT_FALSE(runtime.get_current_namespace().has("sin"));
  EXPECT_FALSE(runtime.get_current_namespace().has("cos"));
}
