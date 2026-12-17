#ifndef ROO__IO__PACKAGED_FILE_SYSTEM_H
#define ROO__IO__PACKAGED_FILE_SYSTEM_H

#include <filesystem>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <roo/io/file_system.h>

namespace Roo
{
  /**
   * Resolve declared application files from an installed distribution.
   *
   * Relative operations on declared files and their parent directories use the
   * distribution. Missing declared paths never fall through to the ordinary
   * filesystem. Undeclared relative paths and absolute paths use the ordinary
   * filesystem.
   */
  class PackagedFileSystem : public FileSystem
  {
   public:
    PackagedFileSystem(std::filesystem::path root,
                       std::vector<std::string> files,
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
    std::string resolve(const std::string& path) const;

    std::filesystem::path root;
    std::set<std::string> files;
    std::set<std::string> directories;
    std::unique_ptr<FileSystem> ordinary;
  };
} // namespace Roo

#endif
