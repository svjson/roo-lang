#ifndef ROO__IO__FILE_SYSTEM_H
#define ROO__IO__FILE_SYSTEM_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <roo/io/read_stream.h>

namespace Roo
{
  enum class FileSystemEntryType
  {
    FILE,
    DIRECTORY,
    OTHER
  };

  struct FileSystemStat
  {
    bool exists = false;
    FileSystemEntryType type = FileSystemEntryType::OTHER;
    std::uintmax_t size = 0;
    long modified_ms = 0;
  };

  struct DirectoryEntry
  {
    std::string name;
    std::string path;
    FileSystemEntryType type = FileSystemEntryType::OTHER;
    bool hidden = false;
    bool symlink = false;
  };

  class FileSystem
  {
   public:
    virtual ~FileSystem() = default;

    virtual const std::string read(const std::string& file_name) = 0;
    /** Open an owned binary stream, if this filesystem supports streaming. */
    virtual std::unique_ptr<ReadStream> open_read(const std::string& file_name);
    virtual void write(const std::string& file_name, const std::string& contents);
    virtual void write_atomically(const std::string& file_name, const std::string& contents);
    virtual void copy_file(const std::string& source, const std::string& destination);
    std::string create_directory(const std::string& path);
    virtual std::string create_directory(const std::string& path, bool create_parents);
    virtual void remove_tree(const std::string& path);
    virtual void create_symlink(const std::string& source, const std::string& link);
    virtual bool is_symlink(const std::string& path);
    virtual std::string read_symlink(const std::string& path);
    virtual std::vector<DirectoryEntry> list_directory(const std::string& path);
    virtual FileSystemStat stat(const std::string& path);
    virtual bool exists(const std::string& path);
    virtual bool is_file(const std::string& path);
    virtual bool is_directory(const std::string& path);
    virtual std::string absolute_path(const std::string& path);
    virtual std::string current_directory();
    virtual std::string home_directory();
    virtual std::string tmp_dir();
  };
} // namespace Roo

#endif
