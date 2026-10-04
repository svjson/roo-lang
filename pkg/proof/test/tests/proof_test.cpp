#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <roo/io/dir_root_file_system.h>
#include <roo/runtime.h>
#include <roo/runtime/dict.h>

#include <gtest/gtest.h>
#include <proof/native.h>
#include <roo-package/application.h>
#include <roo-package/manifest.h>
#include <roo-package/native_loader.h>

namespace
{
  std::filesystem::path fresh_proof_fixture_root(const std::string& name)
  {
    auto root = std::filesystem::temp_directory_path() / "roo-proof-tests" / name;
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root);
    return root;
  }

  void write_file(const std::filesystem::path& path, const std::string& contents)
  {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path);
    out << contents;
  }

  std::string roo_string(const std::filesystem::path& path)
  {
    return Roo::Package::Application::source_string_literal(path.string());
  }

  bool elapsed_ms_key(const Roo::sptr_val& value)
  {
    return value && value->type == Roo::Value::Type::KEYWORD && value->str() == "elapsed-ms";
  }

  Roo::sptr_val without_elapsed_ms(const Roo::sptr_val& value)
  {
    if (!value)
    {
      return value;
    }

    if (value->type == Roo::Value::Type::VECTOR)
    {
      Roo::sptr_val_v elements;
      for (const auto& element : value->elements())
      {
        elements.push_back(without_elapsed_ms(element));
      }
      return Roo::Value::vector(elements);
    }

    if (value->type == Roo::Value::Type::LIST)
    {
      Roo::sptr_val_v elements;
      for (const auto& element : value->elements())
      {
        elements.push_back(without_elapsed_ms(element));
      }
      return Roo::Value::list(elements);
    }

    if (value->type == Roo::Value::Type::MAP)
    {
      Roo::sptr_val_v elements;
      const auto& map_elements = value->elements();
      for (size_t i = 0; i < map_elements.size(); i += 2)
      {
        if (elapsed_ms_key(map_elements[i]))
        {
          continue;
        }
        elements.push_back(map_elements[i]);
        if (i + 1 < map_elements.size())
        {
          elements.push_back(without_elapsed_ms(map_elements[i + 1]));
        }
      }
      return Roo::Value::map(elements);
    }

    return value;
  }

  std::string without_elapsed_ms_string(const Roo::sptr_val& value)
  {
    return without_elapsed_ms(value)->to_string();
  }

  const Roo::Package::LoadPlan& proof_load_plan()
  {
    static const auto plan = []
    {
      Roo::DirRootFileSystem manifest_fs("/");
      return Roo::Package::resolve_load_plan(
        manifest_fs,
        PROOF_PACKAGE_DIR,
        Roo::Package::ResolveOptions{{PROOF_PACKAGE_REPOSITORY_ROOT}});
    }();
    return plan;
  }

  std::vector<std::string> proof_load_paths(std::vector<std::string> extra = {})
  {
    return Roo::Package::merge_load_paths(proof_load_plan(), extra);
  }

  void configure_proof_runtime(Roo::Runtime& runtime)
  {
    Roo::Package::configure_runtime_namespace_roots(runtime, proof_load_plan());
  }

  std::string sgr(const std::string& code, const std::string& text, const std::string& close)
  {
    return "\033[" + code + "m" + text + "\033[" + close + "m";
  }

  std::string pass_label()
  {
    return sgr("32", "PASS", "39");
  }

  std::string fail_label()
  {
    return sgr("91", "FAIL", "39");
  }

  std::string error_label()
  {
    return sgr("38;5;88", "ERROR", "39");
  }

  std::string simple_pass_label()
  {
    return sgr("32", "    PASS", "39");
  }

  std::string simple_fail_label()
  {
    return sgr("91", "    FAIL", "39");
  }

  std::string simple_error_label()
  {
    return sgr("38;5;88", "   ERROR", "39");
  }

  std::string bold_label(const std::string& text)
  {
    return sgr("1", text, "22");
  }

  void expect_elapsed_ms(const Roo::sptr_val& result)
  {
    auto [found, elapsed] =
      Roo::Dict::find_property(result, Roo::Value::keyword("elapsed-ms"));
    ASSERT_TRUE(found);
    ASSERT_NE(elapsed, nullptr);
    ASSERT_EQ(elapsed->type, Roo::Value::Type::NUMBER);
    EXPECT_GE(elapsed->num().get_double(), 0);
  }

  long elapsed_ms_value(const Roo::sptr_val& result)
  {
    auto [found, elapsed] =
      Roo::Dict::find_property(result, Roo::Value::keyword("elapsed-ms"));
    EXPECT_TRUE(found);
    if (!found || !elapsed) return -1;

    return elapsed->num().get_long();
  }

  void expect_elapsed_ms_for_results(const Roo::sptr_val& results)
  {
    ASSERT_NE(results, nullptr);
    ASSERT_EQ(results->type, Roo::Value::Type::VECTOR);
    for (const auto& result : results->elements())
    {
      expect_elapsed_ms(result);
    }
  }

  void expect_duration_test_results(const Roo::sptr_val& results)
  {
    expect_elapsed_ms_for_results(results);
    ASSERT_EQ(results->elements().size(), 3);
    EXPECT_EQ(without_elapsed_ms_string(results->elements()[0]),
              "{:name duration-pass :status :pass}");
    EXPECT_EQ(without_elapsed_ms_string(results->elements()[1]),
              "{:name duration-fail :status :fail "
              ":message \"Expected truthy expression: false.\" "
              ":failures [{:message \"Expected truthy expression: false.\"}]}");

    const auto error = without_elapsed_ms(results->elements()[2]);
    EXPECT_EQ(Roo::Dict::get_property(error, *Roo::Value::keyword("name"))->str(),
              "duration-error");
    EXPECT_EQ(Roo::Dict::get_property(error, *Roo::Value::keyword("status"))->str(),
              "error");
    EXPECT_NE(Roo::Dict::get_property(error, *Roo::Value::keyword("message"))
                ->str()
                .find("Division by zero\n  in / at <eval>:7:7 - [1 0]"),
              std::string::npos);
  }

  void expect_duration_output_line(const std::string& output, const std::string& prefix)
  {
    const auto line_start = output.find(prefix + " (");
    ASSERT_NE(line_start, std::string::npos) << output;

    const auto line_end = output.find('\n', line_start);
    ASSERT_NE(line_end, std::string::npos) << output;

    const auto timing_end = output.find("ms)", line_start);
    ASSERT_NE(timing_end, std::string::npos) << output;
    EXPECT_LT(timing_end, line_end);
  }

  long summary_duration_ms(const std::string& output)
  {
    const auto summary_start = output.rfind("proof: ");
    EXPECT_NE(summary_start, std::string::npos) << output;
    if (summary_start == std::string::npos) return -1;

    const auto timing_start = output.find(" total (", summary_start);
    EXPECT_NE(timing_start, std::string::npos) << output;
    if (timing_start == std::string::npos) return -1;

    const auto value_start = timing_start + std::string(" total (").size();
    const auto value_end = output.find("ms)", value_start);
    EXPECT_NE(value_end, std::string::npos) << output;
    if (value_end == std::string::npos) return -1;

    return std::stol(output.substr(value_start, value_end - value_start));
  }
} // namespace

TEST(ProofPackage, reports_each_test_result_before_running_the_next_test)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"(
    (ns proof.package-streaming-test
      (:require proof.core))
  )");
  runtime.eval("(clear!)");
  runtime.eval(R"(
    (deftest first-stream-marker
      (prn "first-body"))
    (deftest second-stream-marker
      (prn "second-body"))
  )");

  testing::internal::CaptureStdout();
  auto results = runtime.eval("(run)");
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(without_elapsed_ms_string(results),
            "[{:name first-stream-marker :status :pass} "
            "{:name second-stream-marker :status :pass}]");
  expect_elapsed_ms_for_results(results);

  const auto first_body = output.find("first-body\n");
  const auto first_result = output.find(simple_pass_label() + " first-stream-marker\n");
  const auto second_body = output.find("second-body\n");

  ASSERT_NE(first_body, std::string::npos);
  ASSERT_NE(first_result, std::string::npos);
  ASSERT_NE(second_body, std::string::npos);
  EXPECT_LT(first_body, first_result);
  EXPECT_LT(first_result, second_body);
}

TEST(ProofPackage, simple_reporter_prints_duration_when_requested)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"(
    (ns proof.package-simple-durations-test
      (:require proof.core))
  )");
  runtime.eval("(clear!)");
  runtime.eval(R"(
    (deftest duration-pass
      (is true))
    (deftest duration-fail
      (is false))
    (deftest duration-error
      (/ 1 0))
  )");

  testing::internal::CaptureStdout();
  auto results = runtime.eval("(run-selected {:durations? true})");
  std::string output = testing::internal::GetCapturedStdout();

  expect_duration_test_results(results);
  expect_duration_output_line(output, simple_pass_label() + " duration-pass");
  expect_duration_output_line(output, simple_fail_label() + " duration-fail");
  expect_duration_output_line(output, simple_error_label() + " duration-error");
}

TEST(ProofPackage, summary_duration_covers_selected_test_execution)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"(
    (ns proof.package-summary-duration-test
      (:require proof.core))
  )");
  runtime.eval("(clear!)");
  runtime.eval(R"(
    (def start-ms 0)

    (defun wait-ms [duration]
      (let [start (epoch-ms)]
        (while (< (- (epoch-ms) start) duration)
          nil)))

    (deftest duration-one
      (set! [start-ms] (- (epoch-ms) 112663))
      (wait-ms 25)
      (is true))

    (deftest duration-two
      (wait-ms 25)
      (is true))
  )");

  testing::internal::CaptureStdout();
  auto results = runtime.eval("(run-selected {:durations? true})");
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(without_elapsed_ms_string(results),
            "[{:name duration-one :status :pass} {:name duration-two :status :pass}]");
  expect_elapsed_ms_for_results(results);
  EXPECT_LT(elapsed_ms_value(results->elements()[0]), 10000);
  EXPECT_GE(summary_duration_ms(output), 50);
  EXPECT_LT(summary_duration_ms(output), 10000);
}

TEST(ProofPackage, dynamically_loads_native_syntax_from_package_manifest)
{
  Roo::DirRootFileSystem manifest_fs("/");
  auto plan = Roo::Package::resolve_load_plan(manifest_fs, PROOF_PACKAGE_DIR);

  auto fs = Roo::Package::make_load_path_file_system(plan);
  Roo::Package::LoadedNativePackages native_packages;
  Roo::Runtime runtime(fs.get());
  Roo::Package::configure_runtime_namespace_roots(runtime, plan);
  native_packages = Roo::Package::load_native_libraries(runtime, plan);

  runtime.eval(R"(
    (ns proof.package-dynamic-test
      (:require proof.core))
  )");
  runtime.eval("(clear!)");
  runtime.eval("(deftest dynamic-addition (is (= 4 (+ 2 2))))");

  auto results = runtime.eval("(run)");

  EXPECT_EQ(without_elapsed_ms_string(results), "[{:name dynamic-addition :status :pass}]");
  expect_elapsed_ms_for_results(results);
}

TEST(ProofPackage, deftest_rejects_unknown_lifecycle_directives)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"(
    (ns proof.package-directive-validation-test
      (:require proof.core))
  )");

  EXPECT_THROW(runtime.eval(R"(
    (deftest invalid-directive
      {:around (prn! "not supported")}
      []
      (is true))
  )"),
               std::exception);
}

TEST(ProofPackage, deftest_lowers_lifecycle_directive_forms)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::DirRootFileSystem asset_fs(PROOF_PACKAGE_DIR);
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(asset_fs.read("test/assets/deftest/directive-forms.roo"));

  runtime.eval("(def results (run))");

  EXPECT_EQ(runtime
              .eval(R"(
    (for [result results]
      (select-keys result [:name :status]))
  )")
              ->to_string(),
            "[{:name function-and-inline-directives :status :pass} "
            "{:name lambda-directives :status :pass} "
            "{:name lambda-requiring-an-argument :status :error} "
            "{:name empty-directives :status :pass}]");
  EXPECT_NE(
    runtime.eval("(:message (nth results 2))")->to_string().find("No matching signature"),
    std::string::npos);
  EXPECT_EQ(runtime.eval("events")->to_string(),
            "[:function-before :function-body :function-after "
            ":lambda-before :lambda-body :lambda-after :arity-after]");
}

TEST(ProofPackage, deftest_rejects_invalid_fixture_configuration_bindings)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);
  runtime.eval(R"(
    (ns proof.package-fixture-validation-test
      (:require proof.core
                proof.fixture))
    (deffixture resource {:kind :scoped} :ready)
  )");

  for (const auto& form : {
         "(deftest keyword {:fixture {:resource :config}} [resource] (is true))",
         "(deftest duplicate [resource resource] (is true))",
         "(deftest invalid-map {:fixture [:config]} [resource] (is true))",
       })
  {
    EXPECT_THROW(runtime.eval(form), std::exception) << form;
  }
  runtime.eval("(deftest unknown {:fixture {other :config}} [resource] (is true))");
  EXPECT_EQ(runtime.eval("(:status (run-test (last tests)))")->to_string(), ":error");
  runtime.eval("(deftest valid [resource] (is (= :ready resource)))");
  EXPECT_EQ(runtime.eval("(:status (run-test (last tests)))")->to_string(), ":pass");
}

TEST(ProofPackage, deffixture_rejects_invalid_dependency_declarations)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);
  runtime.eval("(ns proof.package-dependency-validation-test (:require proof.fixture))");

  for (const auto& form : {
         "(deffixture invalid {:kind :scoped} (fn [config [alias :other]] nil))",
         "(deffixture invalid {:kind :scoped} (fn [config [[a b] other]] nil))",
         "(deffixture invalid {:kind :scoped} (fn [config config] nil))",
         "(deffixture invalid {:kind :scoped :fixture {:alias :config}} nil)",
         "(deffixture invalid {:kind :scoped :depends-on [other]} nil)",
       })
  {
    EXPECT_THROW(runtime.eval(form), std::exception) << form;
  }
}

TEST(ProofPackage, deffixture_preserves_lazy_bodies_and_ordinary_function_values)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);
  runtime.eval(R"(
    (ns proof.package-producer-test
      (:require proof.core
                proof.fixture))
    (def calls [])
    (deffixture literal {:kind :scoped}
      (append! calls :literal)
      [:literal])
    (deffixture computed {:kind :scoped}
      (append! calls :computed)
      (let [suffix :computed]
        (fn [config] [config suffix])))
    (deffixture optional {:kind :scoped}
      (fn [config & optional] [config optional]))
    (deffixture callable {}
      (fn [first [second third]] [first second third]))
    (deffixture ignored {:dependencies :not-a-vector
                         :fixture :not-a-map}
      :ready)
    (deftest producers/ordinary
      {:fixture {computed :configured}}
      [literal computed optional callable ignored]
      (is (= [:literal] literal))
      (is (= [:configured :computed] computed))
      (is (= [nil nil] optional))
      (is (= :ready ignored))
      (is (= [1 2 3] (callable 1 [2 3]))))
  )");
  EXPECT_EQ(runtime.eval("calls")->to_string(), "[]");
  EXPECT_EQ(runtime.eval("(:status (run-test (last tests)))")->to_string(), ":pass");
  EXPECT_EQ(runtime.eval("calls")->to_string(), "[:literal :computed]");
  EXPECT_EQ(runtime.eval("(:status (run-test (last tests)))")->to_string(), ":pass");
  EXPECT_EQ(runtime.eval("calls")->to_string(), "[:literal :computed :literal :computed]");
}

TEST(ProofPackage, simple_reporter_displays_every_cleanup_error_in_execution_order)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);
  runtime.eval(R"(
    (ns proof.package-fixture-reporting-test
      (:require proof.core
                proof.fixture))
    (clear!)
    (deffixture resource
      {:kind :scoped
       :test {:after (fn [value config] (raise :example/cleanup "fixture cleanup"))}}
      :ready)
    (deftest cleanup/reports
      {:after (raise :example/cleanup "test cleanup")}
      [[first resource]
       [second resource]]
      (is (= :ready first)))
  )");

  testing::internal::CaptureStdout();
  const auto results = runtime.eval("(run)");
  const auto output = testing::internal::GetCapturedStdout();
  const auto test_error = output.find("After error: test cleanup");
  const auto second_error = output.find("Fixture second after error: fixture cleanup");
  const auto first_error = output.find("Fixture first after error: fixture cleanup");
  ASSERT_NE(test_error, std::string::npos);
  ASSERT_NE(second_error, std::string::npos);
  ASSERT_NE(first_error, std::string::npos);
  EXPECT_LT(test_error, second_error);
  EXPECT_LT(second_error, first_error);
  EXPECT_EQ(results->elements().size(), 1U);
  EXPECT_NE(output.find("1 passed, 0 failed"), std::string::npos);
}

TEST(ProofPackage, deftest_preserves_source_order_around_scenario_forms)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::DirRootFileSystem asset_fs(PROOF_PACKAGE_DIR);
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(asset_fs.read("test/assets/deftest/scenario-order.roo"));

  auto results = runtime.eval("(run)");

  EXPECT_EQ(without_elapsed_ms_string(results), "[{:name scenario-order :status :pass}]");
  EXPECT_EQ(runtime.eval("events")->to_string(),
            "[:before :given :after-given :when :after-when :then :after]");
}

TEST(ProofPackage, runner_loads_discovered_files_through_namespace_require)
{
  const auto root = fresh_proof_fixture_root("namespace-require-discovery");
  write_file(root / "test/sample/a-test.roo",
             R"((ns sample.a-test
  (:require proof.core
            [sample.fixture :as fixture]))

(deftest fixture-loads-once
  (is (= 42 fixture/value)))
)");
  write_file(root / "test/sample/fixture.roo",
             R"((ns sample.fixture)

(def value 42)
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "test").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.runner-package-test
    (:require proof.runner)))");

  auto results = runtime.eval("(proof.runner/run {:package-root " + roo_string(root) +
                              " :config {:test-roots [\"test\"]}})");

  EXPECT_EQ(without_elapsed_ms_string(results),
            "[{:name fixture-loads-once :status :pass}]");
  expect_elapsed_ms_for_results(results);
}

TEST(ProofPackage, runner_loads_all_discovered_namespaces_before_filtering)
{
  const auto root = fresh_proof_fixture_root("filter-after-load");
  write_file(root / "test/app/checkout-test.roo",
             R"((ns app.checkout-test
  (:require proof.core))

(deftest checkout-total
  (is true))
)");
  write_file(root / "test/app/admin-test.roo",
             R"((ns app.admin-test
  (:require proof.core))

(def loaded? true)

(deftest hidden-failure
  (is false))
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "test").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.runner-filter-test
    (:require proof.runner)))");

  auto results = runtime.eval("(proof.runner/run {:package-root " + roo_string(root) +
                              " :config {:test-roots [\"test\"] "
                              ":namespace \"app.checkout-test\"}})");

  EXPECT_EQ(without_elapsed_ms_string(results), "[{:name checkout-total :status :pass}]");
  EXPECT_EQ(runtime.eval("app.admin-test/loaded?")->to_string(), "true");
}

TEST(ProofPackage, runner_accepts_configured_test_file)
{
  const auto root = fresh_proof_fixture_root("positional-test-file");
  write_file(root / "test/app/checkout-test.roo",
             R"((ns app.checkout-test
  (:require proof.core))

(deftest checkout-total
  (is true))
)");
  write_file(root / "test/app/admin-test.roo",
             R"((ns app.admin-test
  (:require proof.core))

(deftest hidden-failure
  (is false))
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "test").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.runner-positional-file-test
    (:require proof.runner)))");

  auto results = runtime.eval("(proof.runner/run {:package-root " + roo_string(root) +
                              " :config {:test-roots "
                              "[\"test/app/checkout-test.roo\"]}})");

  EXPECT_EQ(without_elapsed_ms_string(results), "[{:name checkout-total :status :pass}]");
  expect_elapsed_ms_for_results(results);
}

TEST(ProofPackage, direct_cli_reports_unknown_argument)
{
  const auto root = fresh_proof_fixture_root("unknown-cli-argument");
  write_file(root / "test/app/failing-test.roo",
             R"((ns app.failing-test
  (:require proof.core))

(deftest should-not-run
  (is false))
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "test").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.direct-cli-unknown-argument-test
    (:require proof.cli)))");

  testing::internal::CaptureStdout();
  auto status = runtime.eval("(proof.cli/main [\"--wat\"])");
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(status->to_string(), "2");
  EXPECT_NE(output.find("Unknown option: --wat.\n"), std::string::npos);
  EXPECT_EQ(output.find("Usage:"), std::string::npos);
  EXPECT_EQ(output.find("should-not-run"), std::string::npos);
  EXPECT_EQ(output.find("FAIL"), std::string::npos);
}

TEST(ProofPackage, runner_supports_tree_reporter_grouped_by_test_file)
{
  const auto root = fresh_proof_fixture_root("tree-reporter");
  write_file(root / "test/app/checkout-test.roo",
             R"((ns app.checkout-test
  (:require proof.core))

(deftest checkout-total
  (is true))

(deftest checkout-discount
  (is (= 5 (+ 2 2))))
)");
  write_file(root / "test/app/profile-test.roo",
             R"((ns app.profile-test
  (:require proof.core))

(deftest profile-page
  (is true))
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "test").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.runner-tree-reporter-test
    (:require proof.runner)))");

  testing::internal::CaptureStdout();
  auto results = runtime.eval("(proof.runner/run {:package-root " + roo_string(root) +
                              " :config {:test-roots [\"test\"] "
                              ":reporter :tree}})");
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(without_elapsed_ms_string(results),
            "[{:name checkout-total :status :pass} "
            "{:name checkout-discount :status :fail :message \"Expected 5, got 4.\" "
            ":failures [{:message \"Expected 5, got 4.\"}]} "
            "{:name profile-page :status :pass}]");
  EXPECT_NE(output.find(bold_label("test/app/checkout-test.roo") + "\n" + "├── " +
                        pass_label() + " - checkout-total\n" + "└── " + fail_label() +
                        " - checkout-discount\n"
                        "    - Expected 5, got 4.\n"),
            std::string::npos);
  EXPECT_NE(output.find(bold_label("test/app/profile-test.roo") + "\n" + "└── " +
                        pass_label() + " - profile-page\n"),
            std::string::npos);
}

TEST(ProofPackage, tree_reporter_prints_duration_when_requested)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"(
    (ns proof.package-tree-durations-test
      (:require proof.core))
  )");
  runtime.eval("(clear!)");
  runtime.eval(R"(
    (deftest duration-pass
      (is true))
    (deftest duration-fail
      (is false))
    (deftest duration-error
      (/ 1 0))
  )");

  testing::internal::CaptureStdout();
  auto results = runtime.eval("(run-selected {:reporter :tree :durations? true})");
  std::string output = testing::internal::GetCapturedStdout();

  expect_duration_test_results(results);
  EXPECT_NE(output.find(bold_label("proof.package-tree-durations-test") + "\n"),
            std::string::npos);
  expect_duration_output_line(output, "├── " + pass_label() + " - duration-pass");
  expect_duration_output_line(output, "├── " + fail_label() + " - duration-fail");
  expect_duration_output_line(output, "└── " + error_label() + " - duration-error");
}

TEST(ProofPackage, package_tool_merges_cli_args_over_package_config)
{
  const auto root = fresh_proof_fixture_root("cli-config");
  write_file(root / "spec/app/checkout-test.roo",
             R"((ns app.checkout-test
  (:require proof.core))

(deftest checkout-total
  (is true))

(deftest checkout-discount
  (is true))
)");
  write_file(root / "test/app/ignored-test.roo",
             R"((ns app.ignored-test
  (:require proof.core))

(deftest ignored-failure
  (is false))
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "spec").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.tool-cli-args-test
    (:require proof.tool)))");

  testing::internal::CaptureStdout();
  auto status = runtime.eval("(proof.tool/run! {:package-root " + roo_string(root) +
                             " :config {:test-roots [\"test\"] "
                             ":filter \"ignored*\" "
                             ":durations? true} "
                             ":args [\"--test-root\" \"spec\" "
                             "\"--filter=checkout-discount\" "
                             "\"--reporter\" \"tree\" "
                             "\"--no-durations\"]})");
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(status->to_string(), "0");
  EXPECT_NE(output.find(bold_label("spec/app/checkout-test.roo") + "\n" + "└── " +
                        pass_label() + " - checkout-discount\n"),
            std::string::npos);
  EXPECT_EQ(output.find("checkout-discount ("), std::string::npos);
}

TEST(ProofPackage, direct_cli_prints_help_without_loading_tests)
{
  const auto root = fresh_proof_fixture_root("runner-help");
  write_file(root / "test/app/failing-test.roo",
             R"((ns app.failing-test
  (:require proof.core))

(deftest should-not-run
  (is false))
)");

  Roo::DirRootFileSystem fs(proof_load_paths({(root / "test").string()}));
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"((ns proof.direct-cli-help-test
    (:require proof.cli)))");

  testing::internal::CaptureStdout();
  auto status = runtime.eval("(proof.cli/main [\"--help\"])");
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(status->to_string(), "0");
  EXPECT_NE(output.find("Usage: roo proof [<test-path>...]"), std::string::npos);
  EXPECT_NE(output.find("<test-path>"), std::string::npos);
  EXPECT_NE(output.find("--reporter <simple|tree>"), std::string::npos);
  EXPECT_NE(output.find("--durations"), std::string::npos);
  EXPECT_EQ(output.find("should-not-run"), std::string::npos);
  EXPECT_EQ(output.find("FAIL"), std::string::npos);
}

// These package-tool integration tests intentionally resolve Proof and its dependencies
// from the repository package stage prepared for the test target.
TEST(ProofPackage, package_tool_forwards_cli_args_to_proof)
{
  const auto root = std::filesystem::path(PROOF_PACKAGE_DIR) / "test/assets/dynamic-smoke";

  Roo::DirRootFileSystem manifest_fs("/");
  auto plan = Roo::Package::resolve_load_plan(
    manifest_fs,
    root.string(),
    Roo::Package::ResolveOptions{{PROOF_PACKAGE_REPOSITORY_ROOT}});

  auto fs = Roo::Package::make_load_path_file_system(plan);
  Roo::Package::LoadedNativePackages native_packages;
  Roo::Runtime runtime(fs.get());
  Roo::Package::configure_runtime_namespace_roots(runtime, plan);
  native_packages = Roo::Package::load_native_libraries(runtime, plan);
  Roo::Package::load_autoloads(runtime, plan);

  testing::internal::CaptureStdout();
  auto results = Roo::Package::Application::invoke_tool(
    runtime,
    plan,
    "proof",
    "run",
    {"--reporter=tree", "--durations", "--filter", "discovered-proof"});
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(without_elapsed_ms_string(results), "0");
  EXPECT_NE(output.find(bold_label("test/smoke/discovered.roo") + "\n"), std::string::npos);
  expect_duration_output_line(output, "└── " + pass_label() + " - discovered-proof");
}

TEST(ProofPackage, package_tool_returns_one_for_a_failing_test_run)
{
  const auto root = std::filesystem::path(PROOF_PACKAGE_DIR) / "test/assets/dynamic-failure";

  Roo::DirRootFileSystem manifest_fs("/");
  auto plan = Roo::Package::resolve_load_plan(
    manifest_fs,
    root.string(),
    Roo::Package::ResolveOptions{{PROOF_PACKAGE_REPOSITORY_ROOT}});

  auto fs = Roo::Package::make_load_path_file_system(plan);
  Roo::Package::LoadedNativePackages native_packages;
  Roo::Runtime runtime(fs.get());
  Roo::Package::configure_runtime_namespace_roots(runtime, plan);
  native_packages = Roo::Package::load_native_libraries(runtime, plan);
  Roo::Package::load_autoloads(runtime, plan);

  testing::internal::CaptureStdout();
  auto status = Roo::Package::Application::invoke_tool(runtime, plan, "proof", "run", {});
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(status->to_string(), "1");
  EXPECT_NE(output.find(simple_fail_label() + " reports-failure\n"), std::string::npos);
}

TEST(ProofPackage, package_tool_returns_two_for_invalid_arguments)
{
  const auto root = std::filesystem::path(PROOF_PACKAGE_DIR) / "test/assets/dynamic-smoke";

  Roo::DirRootFileSystem manifest_fs("/");
  auto plan = Roo::Package::resolve_load_plan(
    manifest_fs,
    root.string(),
    Roo::Package::ResolveOptions{{PROOF_PACKAGE_REPOSITORY_ROOT}});

  auto fs = Roo::Package::make_load_path_file_system(plan);
  Roo::Package::LoadedNativePackages native_packages;
  Roo::Runtime runtime(fs.get());
  Roo::Package::configure_runtime_namespace_roots(runtime, plan);
  native_packages = Roo::Package::load_native_libraries(runtime, plan);
  Roo::Package::load_autoloads(runtime, plan);

  testing::internal::CaptureStdout();
  auto status =
    Roo::Package::Application::invoke_tool(runtime, plan, "proof", "run", {"--wat"});
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_EQ(status->to_string(), "2");
  EXPECT_NE(output.find("Unknown option: --wat.\n"), std::string::npos);
  EXPECT_EQ(output.find("Discovering proof tests..."), std::string::npos);
}

TEST(ProofPackage, ScenarioFormsRejectTooManyRequiredArguments)
{
  Roo::DirRootFileSystem fs(proof_load_paths());
  Roo::Runtime runtime(Roo::Proof::make_native_namespaces(), &fs);
  configure_proof_runtime(runtime);

  runtime.eval(R"(
    (ns proof.package-scenario-arg-test
      (:require proof.core
                [proof.scenario :as s]))
  )");
  runtime.eval("(clear!)");

  EXPECT_THROW(runtime.eval(R"(
    (deftest invalid-scenario-args
      (s/given 4)
      (s/when [value extra]
        value))
  )"),
               std::exception);
}
