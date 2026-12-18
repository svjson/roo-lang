#ifndef ROO_PACKAGE_MANIFEST_H
#define ROO_PACKAGE_MANIFEST_H

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <roo/io/file_system.h>
#include <roo/namespace_source.h>

namespace Roo
{
  class Runtime;
}

namespace Roo::Package
{
  struct Dependency
  {
    std::string name;
    std::string version;
    std::string path;
  };

  struct DevelopmentOverlay
  {
    std::vector<Dependency> dependencies;
    std::vector<std::string> load_roots;
    std::vector<Roo::NamespaceRoot> namespace_roots;
  };

  enum class ManifestScope
  {
    Production,
    Development,
  };

  struct NativeLibrary
  {
    std::string name;
    std::string version;
    std::string path;
    std::string package_root;
    std::vector<std::string> namespaces;
  };

  struct Manifest
  {
    std::string name;
    std::string version;
    std::string description;
    std::vector<Dependency> dependencies;
    std::vector<std::string> load_roots;
    DevelopmentOverlay development;
    std::map<std::string, std::string> runtimes;
    std::vector<Roo::NamespaceRoot> namespace_roots;
    std::vector<std::string> native_namespaces;
    std::vector<NativeLibrary> native_libraries;
    std::vector<std::string> autoloads;
    std::map<std::string, std::string> config;
    std::map<std::string, std::string> tools;
    std::vector<std::string> entry_points;
    std::string main;
    std::string run;
  };

  struct PackageInfo
  {
    std::string name;
    std::string version;
    std::string package_root;
    std::vector<std::string> load_roots;
    std::vector<std::string> entry_points;
    std::map<std::string, std::string> runtimes;
    std::map<std::string, std::string> config;
    std::map<std::string, std::string> tools;
  };

  struct LoadPlan
  {
    std::string package_root;
    std::vector<std::string> package_roots;
    std::vector<PackageInfo> packages;
    std::vector<std::string> load_paths;
    std::map<std::string, std::string> runtimes;
    std::vector<Roo::NamespaceRoot> namespace_roots;
    std::vector<std::string> native_namespaces;
    std::vector<NativeLibrary> native_libraries;
    std::vector<std::string> autoloads;
    std::vector<std::string> entry_points;
    std::string main;
    std::string run;
  };

  struct ResolveOptions
  {
    std::vector<std::string> package_search_roots;
    ManifestScope root_scope = ManifestScope::Production;
  };

  std::string default_local_repository_root();
  std::vector<std::string> default_package_search_roots();

  /**
   * Find the nearest package root containing path.
   *
   * The search starts at path, or its parent when path names a file, and walks
   * upward until it finds a directory containing package.edn. Returns no value
   * when path is not contained by a package.
   */
  std::optional<std::string> find_package_root(Roo::FileSystem& fs,
                                               const std::string& path);

  Manifest parse_manifest(const std::string& source,
                          const std::string& source_name = "package.edn");
  Manifest read_manifest(Roo::FileSystem& fs,
                         const std::string& manifest_path = "package.edn");
  LoadPlan build_load_plan(const Manifest& manifest,
                           const std::string& package_root,
                           ManifestScope scope = ManifestScope::Production);
  LoadPlan resolve_load_plan(Roo::FileSystem& fs,
                             const std::string& package_root,
                             const ResolveOptions& options = {});

  /** Resolve target native binaries for a source package plan.
   *
   * Each result corresponds to the native library at the same index in the
   * plan. Repositories contain packages by name, optionally under a version
   * directory, with native binaries at their package-declared paths. Missing
   * or mismatched target packages are errors; source binaries are never used
   * as a fallback.
   *
   * Args:
   *   fs: Filesystem containing the target repositories.
   *   plan: Resolved source package plan.
   *   repositories: Target package repository roots, in search order.
   *   target: Target platform identifier.
   *
   * Returns:
   *   Native binary paths in plan order.
   */
  std::vector<std::string> resolve_native_artifacts(
    Roo::FileSystem& fs,
    const LoadPlan& plan,
    const std::vector<std::string>& repositories,
    const std::string& target);

  /**
   * Return runtime load paths with host-provided paths first and
   * resolved package source roots appended in dependency-first order.
   */
  std::vector<std::string> merge_load_paths(
    const LoadPlan& plan,
    const std::vector<std::string>& extra_load_paths = {});

  /**
   * Convenience bridge for embedders that want the standard
   * directory-root filesystem. Callers must keep the returned
   * filesystem alive for the runtime.
   */
  std::unique_ptr<Roo::FileSystem> make_load_path_file_system(
    const LoadPlan& plan,
    const std::vector<std::string>& extra_load_paths = {});

  /**
   * Configure a runtime to use package-declared namespace roots. Call
   * this after constructing the runtime with a filesystem that can
   * read the resolved package paths.
   */
  void configure_runtime_namespace_roots(Roo::Runtime& runtime, const LoadPlan& plan);

  /**
   * Load package-declared bootstrap namespaces. Call this after
   * native package libraries are loaded, so autoload namespaces may require
   * native namespaces. The loader namespace and source name let hosts retain
   * their established bootstrap identity and diagnostics.
   */
  void load_autoloads(
    Roo::Runtime& runtime,
    const LoadPlan& plan,
    const std::string& loader_namespace = "roo.package.autoload",
    const std::string& source_name = "<package-autoload>");
} // namespace Roo::Package

#endif
