#ifndef ROO__IO__PACKAGED_FILE_SYSTEM_H
#define ROO__IO__PACKAGED_FILE_SYSTEM_H

#include <filesystem>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include <roo/io/embedded_file_system.h>
#include <roo/io/file_system.h>

namespace Roo
{
  /**
   * Resolve declared application files from a distribution filesystem or
   * embedded binary data.
   *
   * Relative operations on declared files and their parent directories use the
   * distribution or embedded data. Missing declared distribution paths never
   * fall through to the ordinary filesystem. The distribution filesystem
   * determines whether its files support writing or physical absolute paths.
   * Embedded paths are read-only and have no physical absolute path.
   * Undeclared relative paths and absolute paths use the ordinary filesystem.
   * Embedded byte views must outlive this filesystem.
   */
  class PackagedFileSystem : public FileSystem
  {
   public:
    PackagedFileSystem(std::filesystem::path root,
                       std::vector<std::string> files,
                       std::unique_ptr<FileSystem> ordinary);
    PackagedFileSystem(std::filesystem::path root,
                       std::vector<std::string> disk_files,
                       std::span<const EmbeddedFile> embedded_files,
                       std::unique_ptr<FileSystem> ordinary);
    PackagedFileSystem(std::unique_ptr<FileSystem> distribution,
                       std::vector<std::string> files,
                       std::span<const EmbeddedFile> embedded_files,
                       std::unique_ptr<FileSystem> ordinary);

    const std::string read(const std::string& path) override;
    std::unique_ptr<ReadStream> open_read(const std::string& path) override;
    void write(const std::string& path, const std::string& contents) override;
    void write_atomically(const std::string& path, const std::string& contents) override;
    void copy_file(const std::string& source, const std::string& destination) override;
    using FileSystem::create_directory;
    std::string create_directory(const std::string& path, bool parents) override;
    void remove_tree(const std::string& path) override;
    void create_symlink(const std::string& source, const std::string& link) override;
    bool is_symlink(const std::string& path) override;
    std::string read_symlink(const std::string& path) override;
    std::vector<DirectoryEntry> list_directory(const std::string& path) override;
    FileSystemStat stat(const std::string& path) override;
    bool exists(const std::string& path) override;
    bool is_file(const std::string& path) override;
    bool is_directory(const std::string& path) override;
    std::string absolute_path(const std::string& path) override;
    std::string current_directory() override;
    std::string home_directory() override;
    std::string tmp_dir() override;

   private:
    enum class Storage
    {
      DISK,
      EMBEDDED
    };

    struct Resource
    {
      Storage storage;
      std::uintmax_t size = 0;
    };

    struct Directory
    {
      bool embedded = false;
    };

    bool is_distribution_path(const std::string& path) const;
    bool is_embedded_path(const std::string& path) const;
    FileSystem& storage_for(const std::string& path) const;

    std::unique_ptr<FileSystem> distribution;
    std::map<std::string, Resource> files;
    std::map<std::string, Directory> directories;
    EmbeddedFileSystem embedded;
    std::unique_ptr<FileSystem> ordinary;
  };
} // namespace Roo

#endif
