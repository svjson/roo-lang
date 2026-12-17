
#ifndef ROO__IO__DIR_ROOT_FILE_SYSTEM_H
#define ROO__IO__DIR_ROOT_FILE_SYSTEM_H

#include <string>
#include <vector>

#include <roo/io/file_system.h>

namespace Roo
{
  class DirRootFileSystem : public FileSystem
  {
   private:
    std::vector<std::string> load_paths;

   public:
    DirRootFileSystem(const std::string& root_path);
    DirRootFileSystem(const std::vector<std::string>& load_paths);

    const std::string read(const std::string& file_name) override;
    std::unique_ptr<ReadStream> open_read(const std::string& file_name) override;
    void write(const std::string& file_name, const std::string& contents) override;
    void write_atomically(const std::string& file_name,
                          const std::string& contents) override;
    void copy_file(const std::string& source, const std::string& destination) override;
    using FileSystem::create_directory;
    std::string create_directory(const std::string& path, bool create_parents) override;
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
  };
} // namespace Roo

#endif
