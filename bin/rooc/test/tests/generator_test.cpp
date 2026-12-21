#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef _WIN32
#include <sys/wait.h>
#endif

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <rooc/builder.h>
#include <rooc/generator.h>
#include <rooc/project.h>

using ::testing::HasSubstr;

namespace
{
  std::filesystem::path test_root()
  {
    return std::filesystem::path(ROOC_TEST_ROOT);
  }

  std::filesystem::path build_root()
  {
    return std::filesystem::path(ROOC_TEST_BUILD_ROOT);
  }

  std::filesystem::path staged_package_repository_root()
  {
    return std::filesystem::path(ROOC_TEST_STAGED_PACKAGE_REPOSITORY_ROOT);
  }

  std::string read_file(const std::filesystem::path& path)
  {
    std::ifstream file(path, std::ios::binary);
    std::ostringstream stream;
    stream << file.rdbuf();
    return stream.str();
  }

  void write_file(const std::filesystem::path& path, const std::string& source)
  {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream file(path, std::ios::binary);
    if (!file)
    {
      throw std::runtime_error("Could not write file: " + path.string());
    }
    file << source;
  }

  Rooc::Options cafe_register_options_for(const std::filesystem::path& build_dir)
  {
    Rooc::Options options;
    options.command = "generate";
    options.package_dir = test_root() / "assets/packages/cafe-register";
    options.build_dir = build_dir;
    options.target_name = "test_generated_cafe";
    return options;
  }

  Rooc::Options main_app_options_for(const std::filesystem::path& build_dir)
  {
    Rooc::Options options;
    options.command = "build";
    options.package_dir = test_root() / "assets/main-app";
    options.build_dir = build_dir;
    return options;
  }

  Rooc::Options main_app_options_for(const std::filesystem::path& build_dir,
                                     const std::filesystem::path& package_dir)
  {
    Rooc::Options options;
    options.command = "build";
    options.package_dir = package_dir;
    options.build_dir = build_dir;
    return options;
  }

  Rooc::Options staged_proof_options_for(const std::filesystem::path& build_dir)
  {
    Rooc::Options options;
    options.command = "build";
    options.package_dir =
      staged_package_repository_root() / "proof/test/assets/dynamic-smoke";
    options.build_dir = build_dir;
    options.target_name = "dynamic_smoke_compiled";
    options.package_repository_roots.push_back(staged_package_repository_root().string());
    return options;
  }

  std::string shell_arg(const std::string& value)
  {
    std::string result = "\"";
    for (const char c : value)
    {
      if (c == '"' || c == '\\' || c == '$' || c == '`')
      {
        result += '\\';
      }
      result += c;
    }
    result += "\"";
    return result;
  }

  std::string shell_arg(const std::filesystem::path& path)
  {
    return shell_arg(path.generic_string());
  }

  int command_exit_code(std::string command)
  {
#ifdef _WIN32
    command = "call " + command;
#endif
    const int status = std::system(command.c_str());
#ifdef _WIN32
    return status;
#else
    if (status >= 0 && WIFEXITED(status))
    {
      return WEXITSTATUS(status);
    }
    return status;
#endif
  }

  void create_main_app_fixture(const std::filesystem::path& package_dir,
                               const std::string& main_source)
  {
    std::filesystem::remove_all(package_dir);
    write_file(package_dir / "package.edn",
               R"({:name main-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main})");
    write_file(package_dir / "src/main/app.roo", main_source);
  }

  void create_run_tool_app_fixture(const std::filesystem::path& root)
  {
    std::filesystem::remove_all(root);
    write_file(root / "runner/package.edn",
               R"({:name runner
 :version "0.1.0"
 :load-roots ["src"]
 :tools {run runner.tool/run}})");
    write_file(root / "runner/src/runner/tool.roo",
               R"((ns runner.tool
  (:require [roo.io :as io]))

(defun run [context]
  (io/spit! "run-tool.txt"
            (str (:package-name context) ":"
                 (:tool-package context) ":"
                 (:tool-name context) ":"
                 (:message (:config context)) ":"
                 (if (:application-runtime context) "owned" "missing"))))
)");
    write_file(root / "app/package.edn",
               R"({:name run-app
 :version "0.1.0"
 :dependencies {runner {:path "../runner"}}
 :load-roots ["src"]
 :config {runner {:message "ok"}}
 :run runner})");
    write_file(root / "app/src/run/app.roo", "(ns run.app)\n");
  }

  void create_native_failure_app_fixture(const std::filesystem::path& package_dir)
  {
    std::filesystem::remove_all(package_dir);
    const std::filesystem::path native_library = ROOC_TEST_NATIVE_LIBRARY;
    std::filesystem::create_directories(package_dir / "native");
    std::filesystem::copy_file(native_library,
                               package_dir / "native" / native_library.filename());
    write_file(package_dir / "package.edn",
               R"({:name native-failure-app
 :version "0.1.0"
 :load-roots ["src"]
 :native-libraries [{:name "rooc-test-native"
                     :version "0.1.0"
                     :path "native"
                     :namespaces [rooc.test.native]}]
 :main native-failure.app/main})");
    write_file(package_dir / "src/native-failure/app.roo",
               R"((ns native-failure.app
  (:require rooc.test.native))

(defun main [args]
  (rooc.test.native/fail nil))
)");
  }

  void run_generated_executable(const Rooc::GeneratedProject& project,
                                const std::filesystem::path& build_dir,
                                const std::filesystem::path& run_dir,
                                const std::vector<std::string>& args = {},
                                int expected_exit_code = 0)
  {
    const auto executable =
      build_dir / "build" /
      (project.target_name + std::string(ROOC_TEST_EXECUTABLE_SUFFIX));
    std::string command = shell_arg(std::string(ROOC_TEST_CMAKE_COMMAND)) + " -E chdir " +
                          shell_arg(run_dir) + " " + shell_arg(executable);
    for (const auto& arg : args)
    {
      command += " " + shell_arg(arg);
    }
    ASSERT_EQ(command_exit_code(command), expected_exit_code) << command;
  }
} // namespace

TEST(RoocGenerator, writes_generated_project_files)
{
  // Given
  const auto build_dir = build_root() / "rooc-gtest-generated";
  auto options = cafe_register_options_for(build_dir);
  auto project = Rooc::prepare_project(options);

  // When
  Rooc::generate_project(options, project);

  // Then
  EXPECT_TRUE(std::filesystem::is_regular_file(build_dir / "CMakeLists.txt"));
  EXPECT_TRUE(std::filesystem::is_regular_file(build_dir / "src/main.cpp"));
  EXPECT_TRUE(std::filesystem::is_regular_file(build_dir / "src/embedded_sources.h"));
  EXPECT_TRUE(std::filesystem::is_regular_file(build_dir / "src/embedded_sources.cpp"));
}

TEST(RoocGenerator, generated_project_defines_distribution_install_contract)
{
  // Given
  const auto build_dir = build_root() / "rooc-gtest-generated-install";
  auto options = cafe_register_options_for(build_dir);
  auto project = Rooc::prepare_project(options);

  // When
  Rooc::generate_project(options, project);

  // Then
  EXPECT_THAT(read_file(build_dir / "CMakeLists.txt"),
              HasSubstr("INSTALL_RPATH \"${ROOC_INSTALL_RPATH}\""));
  EXPECT_THAT(read_file(build_dir / "CMakeLists.txt"),
              HasSubstr("RUNTIME_OUTPUT_DIRECTORY \"${CMAKE_BINARY_DIR}\""));
  EXPECT_THAT(read_file(build_dir / "CMakeLists.txt"),
              HasSubstr("RUNTIME_OUTPUT_DIRECTORY_RELEASE \"${CMAKE_BINARY_DIR}\""));
  EXPECT_THAT(read_file(build_dir / "CMakeLists.txt"),
              HasSubstr("install(TARGETS test_generated_cafe"));
  EXPECT_THAT(read_file(build_dir / "CMakeLists.txt"), HasSubstr("RUNTIME DESTINATION bin"));
  EXPECT_THAT(read_file(build_dir / "src/main.cpp"),
              HasSubstr("relocate_native_libraries(package_plan"));
  EXPECT_THAT(read_file(build_dir / "src/main.cpp"), HasSubstr("share/roo/pkg"));
  EXPECT_THAT(read_file(build_dir / "src/embedded_sources.cpp"),
              HasSubstr("roo-packages/cafe-register/1.0.0"));
  EXPECT_THAT(read_file(build_dir / "src/embedded_sources.cpp"),
              ::testing::Not(HasSubstr(test_root().generic_string())));
}

TEST(RoocGenerator, generated_project_splits_bootstrap_runtime_and_embedded_sources)
{
  // Given
  const auto build_dir = build_root() / "rooc-gtest-generated";
  auto options = cafe_register_options_for(build_dir);
  auto project = Rooc::prepare_project(options);

  // When
  Rooc::generate_project(options, project);

  // Then
  const std::string main_cpp = read_file(build_dir / "src/main.cpp");
  const std::string embedded_sources_cpp = read_file(build_dir / "src/embedded_sources.cpp");

  EXPECT_THAT(main_cpp, HasSubstr("Roo::Package::ApplicationRuntimeSpec runtime_spec"));
  EXPECT_THAT(main_cpp, HasSubstr("std::make_unique<Roo::EmbeddedFileSystem>"));
  EXPECT_THAT(main_cpp, HasSubstr("FileSystemNamespaceSource"));
  EXPECT_THAT(main_cpp, HasSubstr("ApplicationRuntime application(*owned_spec)"));
  EXPECT_THAT(main_cpp, HasSubstr("make_application_runtime_factory"));
  EXPECT_THAT(main_cpp, HasSubstr("register_environment"));
  EXPECT_THAT(main_cpp, HasSubstr("roo.compiled.autoload"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("std::array<Roo::EmbeddedFile"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("cafe/run.roo"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("recipe/book.roo"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("embedded_native_libraries"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("embedded_main_function"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("embedded_load_plan"));
  EXPECT_THAT(embedded_sources_cpp, HasSubstr("package.entry_points"));
}

TEST(RoocGenerator, generated_executable_invokes_main_function)
{
  // Given
  const auto build_dir = build_root() / "rooc-gtest-main-build";
  const auto run_dir = build_root() / "rooc-gtest-main-run";
  auto options = main_app_options_for(build_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);
  std::filesystem::remove(run_dir / "main-ran.txt");

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  run_generated_executable(project, build_dir, run_dir);

  // Then
  EXPECT_EQ(read_file(run_dir / "main-ran.txt"), "ok");
}

TEST(RoocGenerator, generated_executable_passes_no_args_to_zero_arity_main)
{
  // Given
  const auto package_dir = build_root() / "rooc-gtest-main-zero-package";
  const auto build_dir = build_root() / "rooc-gtest-main-zero-build";
  const auto run_dir = build_root() / "rooc-gtest-main-zero-run";
  create_main_app_fixture(package_dir,
                          R"((ns main.app)

(defun main []
  (roo.io/spit! "main-ran.txt" "zero"))
)");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);
  std::filesystem::remove(run_dir / "main-ran.txt");

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  run_generated_executable(project, build_dir, run_dir, {"alpha", "beta"});

  // Then
  EXPECT_EQ(read_file(run_dir / "main-ran.txt"), "zero");
}

TEST(RoocGenerator, generated_executable_passes_cli_args_vector_to_one_arity_main)
{
  // Given
  const auto package_dir = build_root() / "rooc-gtest-main-one-package";
  const auto build_dir = build_root() / "rooc-gtest-main-one-build";
  const auto run_dir = build_root() / "rooc-gtest-main-one-run";
  create_main_app_fixture(package_dir,
                          R"((ns main.app)

(defun main [args]
  (roo.io/spit! "main-ran.txt"
                   (str (count args) ":" (nth args 0) ":" (nth args 1))))
)");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);
  std::filesystem::remove(run_dir / "main-ran.txt");

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  run_generated_executable(project, build_dir, run_dir, {"alpha", "beta"});

  // Then
  EXPECT_EQ(read_file(run_dir / "main-ran.txt"), "2:alpha:beta");
}

TEST(RoocGenerator, generated_executable_pads_main_arity_with_nil_values)
{
  // Given
  const auto package_dir = build_root() / "rooc-gtest-main-padded-package";
  const auto build_dir = build_root() / "rooc-gtest-main-padded-build";
  const auto run_dir = build_root() / "rooc-gtest-main-padded-run";
  create_main_app_fixture(package_dir,
                          R"((ns main.app)

(defun main [args x y z]
  (roo.io/spit! "main-ran.txt"
                   (str (count args) ":"
                        (nth args 0) ":"
                        (if x "x" "nil") ":"
                        (if y "y" "nil") ":"
                        (if z "z" "nil"))))
)");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);
  std::filesystem::remove(run_dir / "main-ran.txt");

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  run_generated_executable(project, build_dir, run_dir, {"alpha"});

  // Then
  EXPECT_EQ(read_file(run_dir / "main-ran.txt"), "1:alpha:nil:nil:nil");
}

TEST(RoocGenerator, generated_executable_returns_main_integer_as_exit_code)
{
  // Given
  const auto package_dir = build_root() / "rooc-gtest-main-exit-code-package";
  const auto build_dir = build_root() / "rooc-gtest-main-exit-code-build";
  const auto run_dir = build_root() / "rooc-gtest-main-exit-code-run";
  create_main_app_fixture(package_dir,
                          R"((ns main.app)

(defun main
  "Return a nonzero process exit code for generator testing.

  Args:
  - `args`: Command line arguments, which are unused by this fixture.

  Returns:
  Exit code `7`."
  [args]
  7)
)");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);

  // Then
  run_generated_executable(project, build_dir, run_dir, {}, 7);
}

TEST(RoocGenerator, generated_executable_invokes_run_tool)
{
  // Given
  const auto fixture_root = build_root() / "rooc-gtest-run-tool-fixture";
  const auto package_dir = fixture_root / "app";
  const auto build_dir = build_root() / "rooc-gtest-run-tool-build";
  const auto run_dir = build_root() / "rooc-gtest-run-tool-run";
  create_run_tool_app_fixture(fixture_root);
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);
  std::filesystem::remove(run_dir / "run-tool.txt");

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  run_generated_executable(project, build_dir, run_dir);

  // Then
  EXPECT_EQ(read_file(run_dir / "run-tool.txt"), "run-app:runner:run:ok:owned");
}

// This test intentionally consumes Proof and its dependencies from the repository package
// stage prepared by stage_proof_package.
TEST(RoocStagedPackageIntegration, generated_executable_runs_proof_with_native_dependencies)
{
  // Given
  const auto build_dir = build_root() / "rooc-gtest-native-build";
  const auto run_dir = build_root() / "rooc-gtest-native-run";
  auto options = staged_proof_options_for(build_dir);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  run_generated_executable(project, build_dir, run_dir);

  // Then
  SUCCEED();
}

TEST(RoocGenerator, generated_executable_reports_native_failure_without_teardown_crash)
{
  // Given
  const auto fixture_root = build_root() / "rooc-gtest-native-failure-fixture";
  const auto build_dir = build_root() / "rooc-gtest-native-failure-build";
  const auto run_dir = build_root() / "rooc-gtest-native-failure-run";
  create_native_failure_app_fixture(fixture_root);
  auto options = main_app_options_for(build_dir, fixture_root);
  auto project = Rooc::prepare_project(options);
  std::filesystem::create_directories(run_dir);

  // When
  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);

  // Then
  run_generated_executable(project, build_dir, run_dir, {}, 1);
}

#if defined(__linux__)
TEST(RoocGenerator, generates_android_shared_library_with_target_native_artifacts)
{
  const auto root = build_root() / "rooc-gtest-android-generation";
  const auto package_dir = root / "source";
  const auto repository = root / "target";
  const auto build_dir = root / "generated";
  std::filesystem::remove_all(root);
  const std::string manifest = R"({:name android-app
 :version "0.1.0"
 :load-roots ["src"]
 :native-libraries [{:name "android-native"
                     :path "native"
                     :namespaces [android.native]}]
 :main android.app/main
 :config {rooc {:profiles {:release {:output-dir "dist"
                                    :resources []
                                    :platforms {:android {:artifact :shared-library
                                                          :output-dir "dist/android"}}}}}}})";
  write_file(package_dir / "package.edn", manifest);
  write_file(package_dir / "src/android/app.roo", "(ns android.app)\n(defun main [] 0)\n");
  write_file(package_dir / "native/libandroid-native.so", "host");
  write_file(repository / "android-app/package.edn", manifest);
  write_file(repository / "android-app/native/libandroid-native.so", "target");
  auto options = main_app_options_for(build_dir, package_dir);
  options.profile = "release";
  options.target = "android-arm64";
  options.roo_sdk = root / "roo-sdk";
  options.toolchain = root / "toolchain.cmake";
  options.android_api = 24;
  options.native_repository_roots.push_back(repository.string());

  const auto project = Rooc::prepare_project(options);
  Rooc::generate_project(options, project);

  const std::string cmake = read_file(build_dir / "CMakeLists.txt");
  EXPECT_THAT(cmake, HasSubstr("add_library(android_app SHARED"));
  EXPECT_THAT(cmake, HasSubstr((root / "roo-sdk/lib/libroo.so").string()));
  EXPECT_THAT(cmake, HasSubstr(
    (repository / "android-app/native/libandroid-native.so").string()));
  EXPECT_THAT(cmake, HasSubstr("DESTINATION \"lib\""));
  EXPECT_THAT(read_file(build_dir / "src/main.cpp"),
              HasSubstr("Roo::Package::use_native_library_names(package_plan)"));
}

TEST(RoocGenerator, loads_relocated_shared_library_distribution)
{
  const auto package_dir = build_root() / "rooc-gtest-shared-package";
  const auto build_dir = build_root() / "rooc-gtest-shared-build";
  const auto relocated = build_root() / "rooc-gtest-shared-relocated";
  std::filesystem::remove_all(package_dir);
  std::filesystem::remove_all(relocated);
  const std::filesystem::path native_library = ROOC_TEST_NATIVE_LIBRARY;
  std::filesystem::create_directories(package_dir / "native");
  std::filesystem::copy_file(native_library,
                             package_dir / "native" / native_library.filename());
  write_file(package_dir / "package.edn",
             R"({:name shared-app
 :version "0.1.0"
 :load-roots ["src"]
 :native-libraries [{:name "rooc-test-native"
                     :version "0.1.0"
                     :path "native"
                     :namespaces [rooc.test.native]}]
 :main shared.app/main
 :config {rooc {:profiles {:release {:artifact :shared-library
                                    :output-dir "dist"
                                    :resources [{:path "assets/message.txt"
                                                 :storage :disk}]}}}}})");
  write_file(package_dir / "src/shared/app.roo",
             R"((ns shared.app
  (:require [roo.io :as io]
            rooc.test.native))

(defun main [args]
  (if (= (count args) 1)
    (rooc.test.native/fail nil)
    (if (= (io/slurp! "assets/message.txt") "from shared") 7 9)))
)");
  write_file(package_dir / "assets/message.txt", "from shared");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);

  Rooc::generate_project(options, project);
  const std::string cmake = read_file(build_dir / "CMakeLists.txt");
  EXPECT_THAT(cmake, HasSubstr("add_library(shared_app SHARED"));
  EXPECT_THAT(cmake, HasSubstr("LIBRARY DESTINATION lib"));
  EXPECT_THAT(read_file(build_dir / "src/main.cpp"),
              HasSubstr("int roo_application_run(int argc, char** argv)"));
  EXPECT_THAT(read_file(build_dir / "src/main.cpp"),
              HasSubstr("int roo_application_run_with_file_systems("));
  Rooc::build_project(options, project);

  const auto output = package_dir / "dist";
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "lib/libshared_app.so"));
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "assets/message.txt"));
  EXPECT_EQ(read_file(output / ".rooc-resources"),
            std::string("assets/message.txt\0", 19));
  ASSERT_TRUE(std::filesystem::is_regular_file(
    output / "share/roo/pkg/shared-app/0.1.0/native/librooc-test-native.so"));
  ASSERT_TRUE(std::filesystem::is_regular_file(
    output / "lib/librooc-test-native-dependency.so.1.0.0"));
  std::filesystem::rename(output, relocated);
  std::filesystem::remove_all(package_dir);

  const auto run_dir = build_root() / "rooc-gtest-shared-run";
  std::filesystem::create_directories(run_dir);
  const auto log = run_dir / "shared-host.log";
  const std::string command =
    shell_arg(std::string(ROOC_TEST_CMAKE_COMMAND)) + " -E chdir " + shell_arg(run_dir) +
    " " + shell_arg(std::string(ROOC_TEST_APPLICATION_HOST)) + " " +
    shell_arg(relocated / "lib/libshared_app.so");
  EXPECT_EQ(command_exit_code(command + " > " + shell_arg(log) + " 2>&1"), 7);
  EXPECT_EQ(command_exit_code(command + " fail > " + shell_arg(log) + " 2>&1"), 1);
  EXPECT_THAT(read_file(log), HasSubstr("native test failure"));

  const auto host_resources = build_root() / "rooc-gtest-host-resources";
  write_file(host_resources / "assets/message.txt", "from shared");
  std::filesystem::remove(relocated / "assets/message.txt");
  EXPECT_EQ(command_exit_code(command + " --distribution " + shell_arg(host_resources) +
                              " > " + shell_arg(log) + " 2>&1"), 7);
}

TEST(RoocGenerator, built_distribution_relocates_native_package_libraries)
{
  const auto package_dir = build_root() / "rooc-gtest-native-distribution-package";
  const auto build_dir = build_root() / "rooc-gtest-native-distribution-build";
  const auto relocated = build_root() / "rooc-gtest-native-distribution-relocated";
  const auto run_dir = build_root() / "rooc-gtest-native-distribution-run";
  create_native_failure_app_fixture(package_dir);
  std::filesystem::remove_all(relocated);
  std::filesystem::create_directories(run_dir);
  write_file(package_dir / "package.edn",
             R"({:name native-failure-app
 :version "0.1.0"
 :load-roots ["src"]
 :native-libraries [{:name "rooc-test-native"
                     :version "0.1.0"
                     :path "native"
                     :namespaces [rooc.test.native]}]
 :main native-failure.app/main
 :config {rooc {:profiles {:release {:output-dir "dist/linux-release"
                                    :resources []}}}}})");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);

  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  const auto output = package_dir / "dist/linux-release";
  ASSERT_TRUE(std::filesystem::is_regular_file(
    output / "share/roo/pkg/native-failure-app/0.1.0/native/librooc-test-native.so"));
  ASSERT_TRUE(
    std::filesystem::is_symlink(output / "lib/librooc-test-native-dependency.so.1"));
  ASSERT_TRUE(std::filesystem::is_regular_file(
    output / "lib/librooc-test-native-dependency.so.1.0.0"));
  const auto native_module =
    output / "share/roo/pkg/native-failure-app/0.1.0/native/librooc-test-native.so";
  const auto rpath_log = run_dir / "native-rpath.log";
  const std::string rpath_command = "patchelf --print-rpath " + shell_arg(native_module) +
                                    " > " + shell_arg(rpath_log) + " 2>&1";
  ASSERT_EQ(command_exit_code(rpath_command), 0);
  EXPECT_THAT(read_file(rpath_log), HasSubstr("$ORIGIN/../../../../../../lib"));
  std::filesystem::rename(output, relocated);
  std::filesystem::remove_all(package_dir);
  const auto log = run_dir / "native-distribution.log";
  const std::string command =
    shell_arg(std::string(ROOC_TEST_CMAKE_COMMAND)) + " -E chdir " + shell_arg(run_dir) +
    " " + shell_arg(relocated / "bin/native_failure_app") + " > " + shell_arg(log) + " 2>&1";
  EXPECT_EQ(command_exit_code(command), 1);
  EXPECT_THAT(read_file(log), HasSubstr("native test failure"));
}

TEST(RoocGenerator, built_distribution_reads_relocated_resources_without_cwd_fallback)
{
  const auto package_dir = build_root() / "rooc-gtest-distribution-package";
  const auto build_dir = build_root() / "rooc-gtest-distribution-build";
  const auto relocated = build_root() / "rooc-gtest-distribution-relocated";
  const auto run_dir = build_root() / "rooc-gtest-distribution-run";
  std::filesystem::remove_all(package_dir);
  std::filesystem::remove_all(relocated);
  std::filesystem::remove_all(run_dir);
  write_file(package_dir / "package.edn",
             R"({:name distribution-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:release {:output-dir "dist/linux-release"
                                    :resources [{:path "assets/original.txt"
                                                 :destination "assets/message.txt"
                                                 :storage :disk}]
                                    :platforms {:linux {:resources [{:path "assets/override.txt"
                                                                    :destination "assets/message.txt"
                                                                    :storage :disk}]}}}}}}})");
  write_file(package_dir / "src/main/app.roo",
             R"((ns main.app
  (:require [roo.io :as io]))

(defun main [args]
  (if (= (count args) 1)
    (io/spit! "assets/message.txt" "updated")
    nil)
  (io/spit! "result.txt" (io/slurp! "assets/message.txt")))
)");
  write_file(package_dir / "assets/original.txt", "from base");
  write_file(package_dir / "assets/override.txt", "from override");
  write_file(run_dir / "assets/message.txt", "from cwd");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);

  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  const auto output = package_dir / "dist/linux-release";
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "bin/distribution_app"));
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "assets/message.txt"));
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "lib/libroo.so"));
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "lib/libroo-package.so"));
  EXPECT_FALSE(std::filesystem::exists(output / "lib/test"));
  std::filesystem::rename(output, relocated);
  std::filesystem::remove_all(package_dir);
  const auto executable = relocated / "bin/distribution_app";
  const std::string command = shell_arg(std::string(ROOC_TEST_CMAKE_COMMAND)) +
                              " -E chdir " + shell_arg(run_dir) + " " +
                              shell_arg(executable);
  ASSERT_EQ(command_exit_code(command), 0);
  EXPECT_EQ(read_file(run_dir / "result.txt"), "from override");
  std::filesystem::remove(run_dir / "result.txt");
  ASSERT_EQ(command_exit_code(command + " update"), 0);
  EXPECT_EQ(read_file(relocated / "assets/message.txt"), "updated");
  EXPECT_EQ(read_file(run_dir / "result.txt"), "updated");
  EXPECT_EQ(read_file(run_dir / "assets/message.txt"), "from cwd");

  std::filesystem::remove(relocated / "assets/message.txt");
  std::filesystem::remove(run_dir / "result.txt");
  EXPECT_EQ(command_exit_code(command), 1);
  EXPECT_FALSE(std::filesystem::exists(run_dir / "result.txt"));
}

TEST(RoocGenerator, built_distribution_reads_embedded_and_disk_resources)
{
  const auto package_dir = build_root() / "rooc-gtest-mixed-distribution-package";
  const auto build_dir = build_root() / "rooc-gtest-mixed-distribution-build";
  const auto relocated = build_root() / "rooc-gtest-mixed-distribution-relocated";
  const auto run_dir = build_root() / "rooc-gtest-mixed-distribution-run";
  std::filesystem::remove_all(package_dir);
  std::filesystem::remove_all(relocated);
  std::filesystem::remove_all(run_dir);
  write_file(package_dir / "package.edn",
             R"({:name mixed-distribution-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:release {:output-dir "dist"
                                    :resources [{:path "assets/baked.dat"
                                                 :storage :native}
                                                {:path "assets/disk.txt"
                                                 :storage :disk}]}}}}})");
  write_file(package_dir / "src/main/app.roo",
             R"((ns main.app
  (:require [roo.io :as io]))

(defun main [args]
  (io/spit! "embedded-copy.dat" (io/slurp! "assets/baked.dat"))
  (io/spit! "disk-copy.txt" (io/slurp! "assets/disk.txt")))
)");
  const std::string baked("\0\377x", 3);
  write_file(package_dir / "assets/baked.dat", baked);
  write_file(package_dir / "assets/disk.txt", "from distribution");
  write_file(run_dir / "assets/baked.dat", "from cwd");
  write_file(run_dir / "assets/disk.txt", "from cwd");
  auto options = main_app_options_for(build_dir, package_dir);
  auto project = Rooc::prepare_project(options);

  Rooc::generate_project(options, project);
  Rooc::build_project(options, project);
  const auto output = package_dir / "dist";
  EXPECT_FALSE(std::filesystem::exists(output / "assets/baked.dat"));
  ASSERT_TRUE(std::filesystem::is_regular_file(output / "assets/disk.txt"));
  std::filesystem::rename(output, relocated);
  std::filesystem::remove_all(package_dir);
  const std::string command = shell_arg(std::string(ROOC_TEST_CMAKE_COMMAND)) +
                              " -E chdir " + shell_arg(run_dir) + " " +
                              shell_arg(relocated / "bin/mixed_distribution_app");
  ASSERT_EQ(command_exit_code(command), 0);
  EXPECT_EQ(read_file(run_dir / "embedded-copy.dat"), baked);
  EXPECT_EQ(read_file(run_dir / "disk-copy.txt"), "from distribution");
  EXPECT_EQ(read_file(run_dir / "assets/baked.dat"), "from cwd");
  EXPECT_EQ(read_file(run_dir / "assets/disk.txt"), "from cwd");
}
#endif
