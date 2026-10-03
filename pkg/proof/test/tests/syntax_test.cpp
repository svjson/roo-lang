#include <string>

#include <roo/io/dir_root_file_system.h>
#include <roo/runtime.h>

#include <gtest/gtest.h>
#include <proof/native.h>
#include <roo-package/application.h>
#include <roo-package/manifest.h>

class ProofSyntax : public testing::Test
{
 protected:
  Roo::DirRootFileSystem manifest_fs{"/"};
  Roo::Package::LoadPlan plan = Roo::Package::resolve_load_plan(
    manifest_fs,
    PROOF_PACKAGE_DIR,
    Roo::Package::ResolveOptions{{PROOF_PACKAGE_REPOSITORY_ROOT}});
  Roo::DirRootFileSystem fs{Roo::Package::merge_load_paths(plan, {})};
  Roo::Runtime runtime{Roo::Proof::make_native_namespaces(), &fs};

  void SetUp() override
  {
    Roo::Package::configure_runtime_namespace_roots(runtime, plan);
    runtime.eval("(ns proof.syntax-test (:require proof.core))");
  }
};

TEST_F(ProofSyntax, assertions_accept_approximate_equality)
{
  for (const std::string assertion : {"is", "should", "assert", "expect"})
  {
    for (const std::string comparison : {"~=", "roo/~="})
    {
      SCOPED_TRACE(assertion + " " + comparison);
      const auto result = runtime.eval(
        "(select-keys (run-test {:name 'near :body (fn [] (" + assertion + " (" +
        comparison +
        " {:points [[2.5 0]]} {:points [[2.499999989723337 0.000000000001]]})))})"
        " [:status :failures])");
      EXPECT_EQ(*result, *runtime.eval("{:status :pass}"));
    }
  }
}

TEST_F(ProofSyntax, approximate_failure_reports_operands_and_aborts)
{
  for (const std::string assertion : {"is", "should", "assert"})
  {
    SCOPED_TRACE(assertion);
    const auto result = runtime.eval(
      "(select-keys (run-test {:name 'far :body (fn [] (" + assertion +
      " (~= 2.5 3)) (raise \"body continued\"))}) [:status :message :failures])");
    EXPECT_EQ(*result, *runtime.eval(R"(
      {:status :fail
       :message "Expected ~2.5, got 3."
       :failures [{:message "Expected ~2.5, got 3."}]}
    )"));
  }
}

TEST_F(ProofSyntax, approximate_failure_includes_a_nested_diff)
{
  const auto result = runtime.eval(R"(
    (:failures (run-test {:name 'nested
                         :body (fn [] (is (roo/~= [[2.5]] [[3]])))}))
  )");
  EXPECT_EQ(*result, *runtime.eval(R"(
    [{:message "Expected ~[[2.5]], got [[3]]."
      :diff [{:kind :equal
              :value "["}
             {:kind :equal
              :value "  ["}
             {:kind :delete
              :value "    2.5"}
             {:kind :insert
              :value "    3"}
             {:kind :equal
              :value "  ]"}
             {:kind :equal
              :value "]"}]}]
  )"));
}

TEST_F(ProofSyntax, approximate_operands_are_evaluated_once_in_order)
{
  runtime.eval("(def visits 0) (def continued false)");
  for (const std::string actual : {"2.499999989723337", "3"})
  {
    SCOPED_TRACE(actual);
    runtime.eval("(set! [visits] 0) (set! [continued] false)");
    runtime.eval("(run-test {:name 'evaluation :body (fn []"
                 " (expect (~= (do (set! [visits] (+ (* visits 10) 1)) 2.5)"
                 "             (do (set! [visits] (+ (* visits 10) 2)) " +
                 actual +
                 ")))"
                 " (set! [continued] true))})");
    EXPECT_EQ(*runtime.eval("[visits continued]"), *runtime.eval("[12 true]"));
  }
}

TEST_F(ProofSyntax, exact_equality_still_rejects_near_values)
{
  const auto result = runtime.eval(R"(
    (select-keys (run-test {:name 'exact
                           :body (fn [] (is (= 0 0.000000000001)))}) [:status :message])
  )");
  EXPECT_EQ(*result, *runtime.eval(R"(
    {:status :fail
     :message "Expected 0, got 0.0000000000009999999960041972002500187954865396022796630859375."}
  )"));
}
