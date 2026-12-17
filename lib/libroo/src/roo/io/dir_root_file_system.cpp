#include "roo/io/dir_root_file_system.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <memory>
#include <optional>
#include <sstream>
#include <string>

#include <roo/exception.h>
#include <roo/io/read_stream.h>

namespace Roo
{
  namespace
  {
    class FileReadStream : public ReadStream
    {
      std::ifstream stream;
      std::string path;
      std::uint64_t length;

     public:
      explicit FileReadStream(const std::string& path)
        : stream(path, std::ios::binary)
        , path(path)
      {
        if (!stream) throw IOException("Could not open file for reading: '" + path + "'");
        stream.seekg(0, std::ios::end);
        const auto end = stream.tellg();
        if (end < 0) throw IOException("Could not measure file: '" + path + "'");
        length = static_cast<std::uint64_t>(end);
        stream.seekg(0, std::ios::beg);
        if (!stream) throw IOException("Could not seek file: '" + path + "'");
      }

      std::size_t read(std::span<std::byte> buffer) override
      {
        if (buffer.empty()) return 0;
        const auto count = static_cast<std::streamsize>(
          std::min(buffer.size(),
                   static_cast<std::size_t>(std::numeric_limits<std::streamsize>::max())));
        stream.read(reinterpret_cast<char*>(buffer.data()), count);
        if (stream.bad()) throw IOException("Could not read file: '" + path + "'");
        return static_cast<std::size_t>(stream.gcount());
      }

      std::optional<std::uint64_t> seek(std::int64_t offset, SeekOrigin origin) override
      {
        const auto direction = origin == SeekOrigin::START     ? std::ios::beg
                               : origin == SeekOrigin::CURRENT ? std::ios::cur
                                                               : std::ios::end;
        stream.clear();
        stream.seekg(offset, direction);
        if (!stream) throw IOException("Could not seek file: '" + path + "'");
        const auto position = stream.tellg();
        if (position < 0) throw IOException("Could not seek file: '" + path + "'");
        return static_cast<std::uint64_t>(position);
      }

      std::optional<std::uint64_t> size() const override { return length; }
    };

    FileSystemEntryType entry_type(const std::filesystem::file_status& status)
    {
      if (std::filesystem::is_regular_file(status))
      {
        return FileSystemEntryType::FILE;
      }
      if (std::filesystem::is_directory(status))
      {
        return FileSystemEntryType::DIRECTORY;
      }
      return FileSystemEntryType::OTHER;
    }

    long modified_ms(const std::filesystem::path& path)
    {
      std::error_code ec;
      using namespace std::chrono;
      const auto file_time = std::filesystem::last_write_time(path, ec);
      if (ec) return 0;
      const auto system_time = time_point_cast<milliseconds>(
        file_time - std::filesystem::file_time_type::clock::now() + system_clock::now());
      return system_time.time_since_epoch().count();
    }

    bool hidden_name(const std::filesystem::path& path)
    {
      const std::string name = path.filename().string();
      return !name.empty() && name[0] == '.';
    }

    std::string resolve_path(const std::string& load_path, const std::string& file_name)
    {
      return (std::filesystem::path(load_path) / file_name).lexically_normal().string();
    }

    std::filesystem::path readable_path(const std::vector<std::string>& load_paths,
                                        const std::string& path)
    {
      const std::filesystem::path requested(path);
      if (requested.is_absolute())
      {
        return requested.lexically_normal();
      }

      for (const std::string& load_path : load_paths)
      {
        const std::filesystem::path candidate = resolve_path(load_path, path);
        std::error_code ec;
        if (std::filesystem::is_regular_file(candidate, ec))
        {
          return candidate;
        }
      }
      return std::filesystem::path(
        resolve_path(load_paths.empty() ? "." : load_paths.front(), path));
    }

    std::filesystem::path writable_path(const std::vector<std::string>& load_paths,
                                        const std::string& path)
    {
      const std::filesystem::path requested(path);
      if (requested.is_absolute())
      {
        return requested.lexically_normal();
      }
      const std::string root = load_paths.empty() ? "." : load_paths.front();
      return std::filesystem::path(resolve_path(root, path));
    }

    std::string read_file(const std::string& path)
    {
      std::ifstream stream(path);
      if (stream.fail())
      {
        stream.close();
        throw IOException("File not found on load path: '" + path + "'");
      }
      std::stringstream buffer;
      buffer << stream.rdbuf();
      stream.close();
      return buffer.str();
    }

    FileSystemStat stat_path(const std::filesystem::path& path)
    {
      FileSystemStat result;
      std::error_code ec;
      const std::filesystem::file_status status = std::filesystem::status(path, ec);
      if (ec || !std::filesystem::exists(status))
      {
        return result;
      }

      result.exists = true;
      result.type = entry_type(status);
      if (result.type == FileSystemEntryType::FILE)
      {
        result.size = std::filesystem::file_size(path, ec);
        if (ec) result.size = 0;
      }
      result.modified_ms = modified_ms(path);
      return result;
    }

    std::string getenv_or_empty(const char* name)
    {
      if (const char* value = std::getenv(name))
      {
        return value;
      }
      return "";
    }

    std::filesystem::path temporary_sibling(const std::filesystem::path& path)
    {
      static std::atomic<unsigned long long> sequence{0};
      const auto timestamp =
        std::chrono::high_resolution_clock::now().time_since_epoch().count();
      std::filesystem::path temporary = path;
      temporary +=
        ".tmp-" + std::to_string(timestamp) + "-" + std::to_string(sequence.fetch_add(1));
      return temporary;
    }
  } // namespace

  DirRootFileSystem::DirRootFileSystem(const std::string& dir_root)
    : DirRootFileSystem(std::vector<std::string>{dir_root})
  {
  }

  DirRootFileSystem::DirRootFileSystem(const std::vector<std::string>& load_paths)
    : load_paths(load_paths)
  {
  }

  const std::string DirRootFileSystem::read(const std::string& file_name)
  {
    for (auto& load_path : load_paths)
    {
      const std::string relative_path = resolve_path(load_path, file_name);
      try
      {
        return read_file(relative_path);
      }
      catch (const RooException&)
      {
      }
    }
    throw IOException("File not found on load path: '" + file_name + "'");
  }

  std::unique_ptr<ReadStream> DirRootFileSystem::open_read(const std::string& file_name)
  {
    for (const auto& load_path : load_paths)
    {
      const std::string path = resolve_path(load_path, file_name);
      try
      {
        return std::make_unique<FileReadStream>(path);
      }
      catch (const IOException&)
      {
      }
    }
    throw IOException("File not found on load path: '" + file_name + "'");
  }

  void DirRootFileSystem::write(const std::string& file_name, const std::string& contents)
  {
    const std::filesystem::path path = writable_path(load_paths, file_name);
    const auto parent_path = path.parent_path();
    if (!parent_path.empty())
    {
      std::filesystem::create_directories(parent_path);
    }

    std::ofstream stream(path);
    if (stream.fail())
    {
      stream.close();
      throw IOException("Could not write file: '" + path.string() + "'");
    }
    stream << contents;
    stream.close();
  }

  void DirRootFileSystem::write_atomically(const std::string& file_name,
                                           const std::string& contents)
  {
    const std::filesystem::path path = writable_path(load_paths, file_name);
    const auto parent_path = path.parent_path();
    if (!parent_path.empty())
    {
      std::filesystem::create_directories(parent_path);
    }

    const std::filesystem::path temporary = temporary_sibling(path);
    {
      std::ofstream stream(temporary);
      if (stream.fail())
      {
        throw IOException("Could not write temporary file: '" + temporary.string() + "'");
      }
      stream << contents;
      stream.flush();
      if (stream.fail())
      {
        stream.close();
        std::filesystem::remove(temporary);
        throw IOException("Could not write temporary file: '" + temporary.string() + "'");
      }
      stream.close();
    }

    std::error_code error;
    std::filesystem::rename(temporary, path, error);
    if (error)
    {
      std::filesystem::remove(temporary);
      throw IOException("Could not atomically replace file: '" + path.string() +
                        "': " + error.message());
    }
  }

  void DirRootFileSystem::copy_file(const std::string& source,
                                    const std::string& destination)
  {
    const std::filesystem::path source_path = readable_path(load_paths, source);
    const std::filesystem::path destination_path = writable_path(load_paths, destination);
    const auto parent_path = destination_path.parent_path();
    if (!parent_path.empty())
    {
      std::filesystem::create_directories(parent_path);
    }

    std::error_code ec;
    std::filesystem::copy_file(source_path,
                               destination_path,
                               std::filesystem::copy_options::overwrite_existing,
                               ec);
    if (ec)
    {
      throw IOException("Could not copy file: '" + source_path.string() + "' -> '" +
                        destination_path.string() + "': " + ec.message());
    }
  }

  std::string DirRootFileSystem::create_directory(const std::string& path,
                                                  bool create_parents)
  {
    if (path.empty())
    {
      throw IOException("Cannot create directory: empty path.");
    }
    if (path.find('\0') != std::string::npos)
    {
      throw IOException("Cannot create directory: invalid path.");
    }
    const auto requested = std::filesystem::absolute(writable_path(load_paths, path));
    std::error_code ec;
    if (create_parents)
    {
      std::filesystem::create_directories(requested.parent_path(), ec);
      if (ec)
      {
        throw IOException("Could not create directory '" + path + "': " + ec.message());
      }
    }
    const auto parent = std::filesystem::canonical(requested.parent_path(), ec);
    if (ec)
    {
      throw IOException("Could not create directory '" + path + "': " + ec.message());
    }
    const auto target = parent / requested.filename();
    const std::string created_path = target.generic_string();
    if (!std::filesystem::create_directory(target, ec))
    {
      throw IOException("Could not create directory '" + path +
                        "': " + (ec ? ec.message() : "path already exists"));
    }
    return created_path;
  }

  void DirRootFileSystem::remove_tree(const std::string& path)
  {
    const std::filesystem::path target = writable_path(load_paths, path);
    std::error_code ec;
    std::filesystem::remove_all(target, ec);
    if (ec)
    {
      throw IOException("Could not remove path: '" + target.string() + "': " + ec.message());
    }
  }

  void DirRootFileSystem::create_symlink(const std::string& source, const std::string& link)
  {
    const std::filesystem::path source_path = writable_path(load_paths, source);
    const std::filesystem::path link_path = writable_path(load_paths, link);
    const auto parent_path = link_path.parent_path();
    if (!parent_path.empty())
    {
      std::filesystem::create_directories(parent_path);
    }

    std::error_code ec;
    if (std::filesystem::is_directory(source_path, ec))
    {
      std::filesystem::create_directory_symlink(source_path, link_path, ec);
    }
    else
    {
      std::filesystem::create_symlink(source_path, link_path, ec);
    }
    if (ec)
    {
      throw IOException("Could not create symlink: '" + source_path.string() + "' -> '" +
                        link_path.string() + "': " + ec.message());
    }
  }

  bool DirRootFileSystem::is_symlink(const std::string& path)
  {
    const std::filesystem::path target = writable_path(load_paths, path);
    std::error_code ec;
    return std::filesystem::is_symlink(std::filesystem::symlink_status(target, ec));
  }

  std::string DirRootFileSystem::read_symlink(const std::string& path)
  {
    const std::filesystem::path target = writable_path(load_paths, path);
    std::error_code ec;
    const std::filesystem::path link_target = std::filesystem::read_symlink(target, ec);
    if (ec)
    {
      throw IOException("Could not read symlink: '" + target.string() +
                        "': " + ec.message());
    }
    return link_target.lexically_normal().string();
  }

  FileSystemStat DirRootFileSystem::stat(const std::string& path)
  {
    const std::filesystem::path requested(path);
    if (requested.is_absolute())
    {
      return stat_path(requested);
    }

    for (const std::string& load_path : load_paths)
    {
      FileSystemStat result = stat_path(resolve_path(load_path, path));
      if (result.exists)
      {
        return result;
      }
    }
    return stat_path(resolve_path(load_paths.empty() ? "." : load_paths.front(), path));
  }

  bool DirRootFileSystem::exists(const std::string& path)
  {
    return stat(path).exists;
  }

  bool DirRootFileSystem::is_file(const std::string& path)
  {
    FileSystemStat file_stat = stat(path);
    return file_stat.exists && file_stat.type == FileSystemEntryType::FILE;
  }

  bool DirRootFileSystem::is_directory(const std::string& path)
  {
    FileSystemStat file_stat = stat(path);
    return file_stat.exists && file_stat.type == FileSystemEntryType::DIRECTORY;
  }

  std::vector<DirectoryEntry> DirRootFileSystem::list_directory(const std::string& path)
  {
    std::filesystem::path directory;
    const std::filesystem::path requested(path);
    if (requested.is_absolute())
    {
      directory = requested;
    }
    else
    {
      for (const std::string& load_path : load_paths)
      {
        const std::filesystem::path candidate = resolve_path(load_path, path);
        std::error_code ec;
        if (std::filesystem::is_directory(candidate, ec))
        {
          directory = candidate;
          break;
        }
      }
      if (directory.empty())
      {
        directory = resolve_path(load_paths.empty() ? "." : load_paths.front(), path);
      }
    }

    std::error_code ec;
    if (!std::filesystem::is_directory(directory, ec))
    {
      throw IOException("Directory not found on load path: '" + path + "'");
    }

    std::vector<DirectoryEntry> entries;
    for (const std::filesystem::directory_entry& entry :
         std::filesystem::directory_iterator(directory))
    {
      DirectoryEntry result;
      result.name = entry.path().filename().string();
      result.path =
        (std::filesystem::path(path) / result.name).lexically_normal().generic_string();
      result.type = entry_type(entry.status());
      result.hidden = hidden_name(entry.path());
      result.symlink = std::filesystem::is_symlink(entry.symlink_status());
      entries.push_back(result);
    }

    std::sort(entries.begin(),
              entries.end(),
              [](const DirectoryEntry& a, const DirectoryEntry& b)
              { return a.name < b.name; });
    return entries;
  }

  std::string DirRootFileSystem::absolute_path(const std::string& path)
  {
    const std::filesystem::path requested(path);
    if (requested.is_absolute())
    {
      return requested.lexically_normal().string();
    }

    const std::string root = load_paths.empty() ? "." : load_paths.front();
    return std::filesystem::absolute(std::filesystem::path(root) / requested)
      .lexically_normal()
      .string();
  }

  std::string DirRootFileSystem::current_directory()
  {
    return std::filesystem::current_path().string();
  }

  std::string DirRootFileSystem::home_directory()
  {
    std::string home = getenv_or_empty("HOME");
    if (home.empty())
    {
      home = getenv_or_empty("USERPROFILE");
    }
    if (home.empty())
    {
      throw IOException("Could not determine home directory");
    }
    return home;
  }

  std::string DirRootFileSystem::tmp_dir()
  {
    return std::filesystem::temp_directory_path().string();
  }

} // namespace Roo
