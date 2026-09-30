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
  EXPECT_THROW(runtime.eval("(ns roo.math) (def PI 3)"), Roo::NamespaceException);
}

TEST_F(MathNamespace, exposes_pi_and_angle_conversions_through_an_alias)
{
  auto& bare_runtime = use_bare_runtime();
  const auto result = bare_runtime.eval(R"(
    (ns my-app.core (:require [roo.math :as math]))
    [math/PI (math/degrees->radians 180) (math/radians->degrees math/PI)]
  )");
  const auto& entries = result->elements();
  ASSERT_EQ(entries.size(), 3);
  EXPECT_EQ(entries[0]->num().num_type, Roo::Value::NumberType::DOUBLE);
  EXPECT_DOUBLE_EQ(entries[0]->f64(), 3.141592653589793);
  EXPECT_DOUBLE_EQ(entries[1]->f64(), entries[0]->f64());
  EXPECT_DOUBLE_EQ(entries[2]->f64(), 180.0);
}

TEST_F(MathNamespace, exposes_inverse_sine_and_cosine_through_an_alias)
{
  auto& bare_runtime = use_bare_runtime();
  const auto result = bare_runtime.eval(R"(
    (ns my-app.core (:require [roo.math :as math]))
    [(math/acos 0) (math/asin 1)]
  )");
  const auto& entries = result->elements();
  ASSERT_EQ(entries.size(), 2);
  EXPECT_DOUBLE_EQ(entries[0]->f64(), 1.5707963267948966);
  EXPECT_DOUBLE_EQ(entries[1]->f64(), 1.5707963267948966);
}

TEST_F(MathNamespace, exposes_tangent_functions_through_an_alias)
{
  auto& bare_runtime = use_bare_runtime();
  const auto result = bare_runtime.eval(R"(
    (ns my-app.core (:require [roo.math :as math]))
    [(math/tan 0) (math/atan 1) (math/atan2 1 0)]
  )");
  const auto& entries = result->elements();
  ASSERT_EQ(entries.size(), 3);
  EXPECT_DOUBLE_EQ(entries[0]->f64(), 0.0);
  EXPECT_DOUBLE_EQ(entries[1]->f64(), 0.7853981633974483);
  EXPECT_DOUBLE_EQ(entries[2]->f64(), 1.5707963267948966);
}

TEST_F(MathNamespace, exposes_hyperbolic_functions_through_an_alias)
{
  auto& bare_runtime = use_bare_runtime();
  const auto result = bare_runtime.eval(R"(
    (ns my-app.core (:require [roo.math :as math]))
    [(math/cosh 0) (math/sinh 0) (math/tanh 0)]
  )");
  const auto& entries = result->elements();
  ASSERT_EQ(entries.size(), 3);
  EXPECT_DOUBLE_EQ(entries[0]->f64(), 1.0);
  EXPECT_DOUBLE_EQ(entries[1]->f64(), 0.0);
  EXPECT_DOUBLE_EQ(entries[2]->f64(), 0.0);
}
