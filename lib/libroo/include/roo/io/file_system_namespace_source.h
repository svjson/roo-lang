
#ifndef ROO__IO__FILE_SYSTEM_NAMESPACE_SOURCE_H
#define ROO__IO__FILE_SYSTEM_NAMESPACE_SOURCE_H

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <roo/namespace_source.h>

namespace Roo
{
  class FileSystem;

  /**
   * Resolves namespace names to source files under a FileSystem.
   * Dots in namespace names map to path separators; dashes are preserved as-is.
   * A namespace can use either <path>.roo or <path>/_<leaf>.roo. Defining both
   * forms for the same base path is an error.
   * Extensions are tried in priority order (default: .roo).
   */
  class FileSystemNamespaceSource : public NamespaceSource, public NamespaceRootConfigurable
  {
    std::unique_ptr<FileSystem> owned_file_system;
    FileSystem* fs;
    std::vector<std::string> extensions;
    std::vector<NamespaceRoot> namespace_roots;

    std::string ns_to_path(const std::string& ns_name) const;
    std::vector<std::string> namespace_root_paths(const std::string& ns_name) const;
    std::optional<NamespaceFetchResult> fetch_from_base_path(
      const std::string& ns_name,
      const std::string& base_path) const;

    /**
     * @brief Resolve the expected disk path of a namespace in relation to
     * the source of an importing namespace.
     *
     * Given that current_ns_name is known to have been read from
     * current_source_path, the number of namespace segments that map to
     * directories in the path can be derived. Any namespace sharing the
     * same root segment can then be resolved relative to the same root
     * directory.
     *
     * @return an empty string when inference is not applicable.
     */
    std::string infer_path(const std::string& ns_name,
                           const std::string& current_ns_name,
                           const std::string& current_source_path) const;

   public:
    /** Retain the filesystem used to load namespace source files. */
    FileSystemNamespaceSource(std::unique_ptr<FileSystem> fs,
                              std::vector<std::string> extensions,
                              std::vector<NamespaceRoot> namespace_roots);
    explicit FileSystemNamespaceSource(FileSystem* fs);
    FileSystemNamespaceSource(FileSystem* fs, std::vector<std::string> extensions);
    FileSystemNamespaceSource(FileSystem* fs,
                              std::vector<std::string> extensions,
                              std::vector<NamespaceRoot> namespace_roots);
    ~FileSystemNamespaceSource() override;

    void set_namespace_roots(std::vector<NamespaceRoot> namespace_roots) override;

    std::optional<NamespaceFetchResult> fetch(
      const std::string& ns_name,
      const NamespaceResolutionContext& ctx) override;
  };
} // namespace Roo

#endif
