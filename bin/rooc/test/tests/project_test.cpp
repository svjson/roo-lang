#include <filesystem>
#include <fstream>
#include <string>

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <roo/exception.h>
#include <rooc/project.h>

using ::testing::Contains;
using ::testing::Field;

namespace
{
  std::filesystem::path test_root()
  {
    return std::filesystem::path(ROOC_TEST_ROOT);
  }

  std::filesystem::path staged_package_repository_root()
  {
    return std::filesystem::path(ROOC_TEST_STAGED_PACKAGE_REPOSITORY_ROOT);
  }

  Rooc::Options options_for(const std::filesystem::path& package_dir)
  {
    Rooc::Options options;
    options.command = "generate";
    options.package_dir = package_dir;
    options.build_dir = ".rooc";
    return options;
  }

  void write_file(const std::filesystem::path& path, const std::string& contents)
  {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path);
    out << contents;
  }
} // namespace

TEST(RoocProject, prepares_pure_package_with_file_dependency)
{
  // Given
  auto options = options_for(test_root() / "assets/packages/cafe-register");

  // When
  auto project = Rooc::prepare_project(options);

  // Then
  EXPECT_EQ(project.target_name, "cafe_register");
  EXPECT_THAT(project.plan.entry_points, Contains("cafe.run"));
  EXPECT_THAT(project.files, Contains(Field(&Rooc::EmbeddedFile::key, "cafe/run.roo")));
  EXPECT_THAT(project.files, Contains(Field(&Rooc::EmbeddedFile::key, "recipe/book.roo")));
}

TEST(RoocProject, collects_roo_source_files)
{
  // Given
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-roo-source-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             "{:name roo-source-app\n"
             " :version \"0.1.0\"\n"
             " :load-roots [\"src\"]\n"
             " :entry-points [main.app]}\n");
  write_file(root / "src/main/app.roo", "(ns main.app)\n");
  auto options = options_for(root);

  // When
  auto project = Rooc::prepare_project(options);

  // Then
  EXPECT_THAT(project.files, Contains(Field(&Rooc::EmbeddedFile::key, "main/app.roo")));
}

TEST(RoocProject, resolves_versioned_dependency_from_explicit_repository)
{
  // Given
  const auto root =
    std::filesystem::temp_directory_path() / "rooc-project-explicit-repository-test";
  std::filesystem::remove_all(root);
  write_file(root / "app/package.edn",
             "{:name app :version \"0.1.0\" :dependencies {util \"1.0.0\"} "
             ":load-roots [\"src\"]}\n");
  write_file(root / "app/src/app.roo", "(ns app)\n");
  write_file(root / "repository/util/1.0.0/package.edn",
             "{:name util :version \"1.0.0\" :dependencies [] "
             ":load-roots [\"src\"]}\n");
  write_file(root / "repository/util/1.0.0/src/util.roo", "(ns util)\n");
  auto options = options_for(root / "app");
  options.package_repository_roots.push_back((root / "repository").string());

  // When
  auto project = Rooc::prepare_project(options);

  // Then
  EXPECT_THAT(project.files, Contains(Field(&Rooc::EmbeddedFile::key, "util.roo")));
  EXPECT_THAT(project.plan.package_roots,
              Contains((root / "repository/util/1.0.0").generic_string()));
}

TEST(RoocProject, sanitizes_explicit_target_name)
{
  // Given
  auto options = options_for(test_root() / "assets/packages/cafe-register");
  options.target_name = "123 cafe-register";

  // When
  auto project = Rooc::prepare_project(options);

  // Then
  EXPECT_EQ(project.target_name, "_123_cafe_register");
}

// This test intentionally consumes Proof and its dependencies from the repository package
// stage prepared by stage_proof_package.
TEST(RoocStagedPackageIntegration, prepares_proof_with_native_dependencies)
{
  // Given
  auto options =
    options_for(staged_package_repository_root() / "proof/test/assets/dynamic-smoke");
  options.package_repository_roots.push_back(staged_package_repository_root().string());

  // When
  auto project = Rooc::prepare_project(options);

  // Then
  EXPECT_THAT(project.plan.native_libraries,
              Contains(Field(&Roo::Package::NativeLibrary::name, "proof-native")));
  EXPECT_THAT(project.plan.native_namespaces, Contains("proof.syntax"));
  EXPECT_THAT(project.plan.package_roots,
              Contains((staged_package_repository_root() / "cli-trooper").generic_string()));
  EXPECT_THAT(project.files, Contains(Field(&Rooc::EmbeddedFile::key, "core.roo")));
}

#if defined(__linux__)
TEST(RoocProject, selects_profile_with_platform_output_and_declared_files)
{
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-distribution-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             R"({:name distribution-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:debug {:build-type :debug
                                  :output-dir "dist/debug"
                                  :resources []}
                          :release {:build-type :release
                                    :artifact :executable
                                    :output-dir "dist"
                                    :resources [{:path "assets"
                                                 :storage :disk}]
                                    :platforms {:linux {:artifact :shared-library
                                                        :output-dir "dist/linux"}
                                                :android {:artifact :shared-library
                                                          :output-dir "dist/android"}}}}}}})");
  write_file(root / "src/main/app.roo", "(ns main.app)\n(defun main [] 0)\n");
  write_file(root / "assets/message.txt", "from package");
  auto options = options_for(root / ".");
  options.profile = "release";
  auto project = Rooc::prepare_project(options);

  ASSERT_TRUE(project.distribution);
  EXPECT_EQ(project.distribution->profile, "release");
  EXPECT_EQ(project.distribution->artifact, Rooc::Artifact::SHARED_LIBRARY);
  EXPECT_EQ(project.distribution->output_dir, root / "dist/linux");
  ASSERT_EQ(project.distribution->resources.size(), 1u);
  EXPECT_EQ(project.distribution->resources[0].path, "assets/message.txt");

  options.target = "android-arm64";
  project = Rooc::prepare_project(options);
  ASSERT_TRUE(project.distribution);
  EXPECT_EQ(project.distribution->artifact, Rooc::Artifact::SHARED_LIBRARY);
  EXPECT_EQ(project.distribution->output_dir, root / "dist/android");
  options.target.clear();

  options.profile = "debug";
  project = Rooc::prepare_project(options);
  ASSERT_TRUE(project.distribution);
  EXPECT_EQ(project.distribution->artifact, Rooc::Artifact::EXECUTABLE);
}

TEST(RoocProject, rejects_unknown_artifact)
{
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-artifact-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             R"({:name artifact-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:release {:artifact :archive
                                    :output-dir "dist"
                                    :resources []}}}}})");
  write_file(root / "src/main/app.roo", "(ns main.app)\n(defun main [] 0)\n");

  EXPECT_THROW(Rooc::prepare_project(options_for(root)), Roo::RooException);
}

TEST(RoocProject, requires_profile_when_multiple_are_declared)
{
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-ambiguous-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             R"({:name ambiguous-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:first {:output-dir "dist/first"
                                   :resources []}
                          :second {:output-dir "dist/second"
                                    :resources []}}}}})");
  write_file(root / "src/main/app.roo", "(ns main.app)\n(defun main [] 0)\n");

  EXPECT_THROW(Rooc::prepare_project(options_for(root)), Roo::RooException);
}

TEST(RoocProject, rejects_distribution_output_overlapping_compiler_build_dir)
{
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-build-overlap-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             R"({:name build-overlap-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:release {:output-dir "dist/linux"
                                    :resources []}}}}})");
  write_file(root / "src/main/app.roo", "(ns main.app)\n(defun main [] 0)\n");
  auto options = options_for(root);
  options.build_dir = root / "dist/linux";

  EXPECT_THROW(Rooc::prepare_project(options), Roo::RooException);
  EXPECT_FALSE(std::filesystem::exists(options.build_dir));
}

TEST(RoocProject, rejects_output_inside_selected_resources)
{
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-output-overlap-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             R"({:name overlap-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:release {:output-dir "assets/dist"
                                    :resources [{:path "assets"
                                                 :storage :disk}]}}}}})");
  write_file(root / "src/main/app.roo", "(ns main.app)\n(defun main [] 0)\n");
  write_file(root / "assets/message.txt", "from package");

  EXPECT_THROW(Rooc::prepare_project(options_for(root)), Roo::RooException);
}

TEST(RoocProject, overlays_resources_in_order_with_exclusions_and_destinations)
{
  const auto root = std::filesystem::temp_directory_path() / "rooc-project-overlay-test";
  std::filesystem::remove_all(root);
  write_file(root / "package.edn",
             R"({:name overlay-app
 :version "0.1.0"
 :load-roots ["src"]
 :main main.app/main
 :config {rooc {:profiles {:release {:output-dir "dist"
                                    :resources [{:path "assets"
                                                 :storage :disk}]
                                    :platforms {:linux {:resources [{:path "assets/platform"
                                                                    :exclude true}
                                                                   {:path "assets/platform/macos_credits.txt"
                                                                    :destination "assets/credits.txt"
                                                                    :storage :disk}
                                                                   {:path "assets/platform/win_credits.txt"
                                                                    :destination "assets/credits.txt"
                                                                    :storage :native}
                                                                   {:path "assets/banner.txt"
                                                                    :destination "docs/banner.txt"
                                                                    :storage :disk}
                                                                   {:path "extras"
                                                                    :destination "docs/extra"
                                                                    :storage :disk}]}}}}}}})");
  write_file(root / "src/main/app.roo", "(ns main.app)\n(defun main [] 0)\n");
  write_file(root / "assets/message.txt", "message");
  write_file(root / "assets/banner.txt", "banner");
  write_file(root / "assets/platform/macos_credits.txt", "macos");
  write_file(root / "assets/platform/win_credits.txt", "windows");
  write_file(root / "extras/note.txt", "note");

  auto project = Rooc::prepare_project(options_for(root));

  ASSERT_TRUE(project.distribution);
  ASSERT_EQ(project.distribution->resources.size(), 4u);
  EXPECT_EQ(project.distribution->resources[0].path, "assets/credits.txt");
  EXPECT_EQ(project.distribution->resources[0].source,
            root / "assets/platform/win_credits.txt");
  EXPECT_EQ(project.distribution->resources[0].storage, Rooc::ResourceStorage::NATIVE);
  EXPECT_EQ(project.distribution->resources[1].path, "assets/message.txt");
  EXPECT_EQ(project.distribution->resources[1].storage, Rooc::ResourceStorage::DISK);
  EXPECT_EQ(project.distribution->resources[2].path, "docs/banner.txt");
  EXPECT_EQ(project.distribution->resources[3].path, "docs/extra/note.txt");
}
#endif
