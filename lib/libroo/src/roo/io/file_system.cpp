#include "roo/io/file_system.h"

#include <roo/exception.h>
#include <roo/io/read_stream.h>

namespace Roo
{
  std::unique_ptr<ReadStream> FileSystem::open_read(const std::string& file_name)
  {
    throw IOException("File system does not support streaming reads: '" + file_name + "'");
  }

  void FileSystem::write(const std::string& file_name, const std::string&)
  {
    throw IOException("File system does not support writing: '" + file_name + "'");
  }

  void FileSystem::write_atomically(const std::string& file_name, const std::string&)
  {
    throw IOException("File system does not support atomic writing: '" + file_name + "'");
  }

  void FileSystem::copy_file(const std::string& source, const std::string& destination)
  {
    throw IOException("File system does not support copying files: '" + source + "' -> '" +
                      destination + "'");
  }

  std::string FileSystem::create_directory(const std::string& path)
  {
    return create_directory(path, false);
  }

  std::string FileSystem::create_directory(const std::string& path, bool)
  {
    throw IOException("File system does not support creating directories: '" + path + "'");
  }

  void FileSystem::remove_tree(const std::string& path)
  {
    throw IOException("File system does not support removing paths: '" + path + "'");
  }

  void FileSystem::create_symlink(const std::string& source, const std::string& link)
  {
    throw IOException("File system does not support creating symlinks: '" + source +
                      "' -> '" + link + "'");
  }

  bool FileSystem::is_symlink(const std::string& path)
  {
    throw IOException("File system does not support symlink checks: '" + path + "'");
  }

  std::string FileSystem::read_symlink(const std::string& path)
  {
    throw IOException("File system does not support reading symlinks: '" + path + "'");
  }

  std::vector<DirectoryEntry> FileSystem::list_directory(const std::string& path)
  {
    throw IOException("File system does not support listing directories: '" + path + "'");
  }

  FileSystemStat FileSystem::stat(const std::string& path)
  {
    throw IOException("File system does not support stat: '" + path + "'");
  }

  bool FileSystem::exists(const std::string& path)
  {
    return stat(path).exists;
  }

  bool FileSystem::is_file(const std::string& path)
  {
    FileSystemStat file_stat = stat(path);
    return file_stat.exists && file_stat.type == FileSystemEntryType::FILE;
  }

  bool FileSystem::is_directory(const std::string& path)
  {
    FileSystemStat file_stat = stat(path);
    return file_stat.exists && file_stat.type == FileSystemEntryType::DIRECTORY;
  }

  std::string FileSystem::absolute_path(const std::string& path)
  {
    throw IOException("File system does not support absolute paths: '" + path + "'");
  }

  std::string FileSystem::current_directory()
  {
    throw IOException("File system does not support current directory lookup");
  }

  std::string FileSystem::home_directory()
  {
    throw IOException("File system does not support home directory lookup");
  }

  std::string FileSystem::tmp_dir()
  {
    throw IOException("File system does not support tmp directory lookup");
  }
} // namespace Roo
