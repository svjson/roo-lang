#include "roo/io/packaged_file_system.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <roo/exception.h>
#include <roo/io/dir_root_file_system.h>

namespace Roo
{
  namespace
  {
    std::string relative_name(const std::string& name)
    {
      const std::filesystem::path path(name);
      if (path.empty() || path.is_absolute()) return {};
      const auto normalized = path.lexically_normal();
      if (normalized.empty() || normalized == "." || *normalized.begin() == "..") return {};
      return normalized.generic_string();
    }

    std::string parent_name(const std::string& name)
    {
      return std::filesystem::path(name).parent_path().generic_string();
    }
  } // namespace

  PackagedFileSystem::PackagedFileSystem(std::filesystem::path root,
                                         std::vector<std::string> files,
                                         std::unique_ptr<FileSystem> ordinary)
    : root(std::move(root))
    , ordinary(std::move(ordinary))
  {
    if (!this->ordinary)
    {
      throw RooException("Packaged filesystem requires an ordinary filesystem.");
    }
    directories.insert("");
    for (const auto& file : files)
    {
      const std::string name = relative_name(file);
      if (name.empty())
      {
        throw RooException("Invalid packaged file path: '" + file + "'");
      }
      this->files.insert(name);
      auto parent = parent_name(name);
      while (!parent.empty())
      {
        directories.insert(parent);
        parent = parent_name(parent);
      }
    }
  }

  const std::string PackagedFileSystem::read(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (!name.empty() && files.count(name))
    {
      std::ifstream stream(root / name, std::ios::binary);
      if (!stream)
      {
        throw IOException("Packaged file missing: '" + path + "'");
      }
      return std::string(std::istreambuf_iterator<char>(stream),
                         std::istreambuf_iterator<char>());
    }
    return ordinary->read(path);
  }

  void PackagedFileSystem::write(const std::string& path, const std::string& contents)
  {
    ordinary->write(path, contents);
  }

  void PackagedFileSystem::write_atomically(const std::string& path,
                                            const std::string& contents)
  {
    ordinary->write_atomically(path, contents);
  }

  void PackagedFileSystem::copy_file(const std::string& source,
                                     const std::string& destination)
  {
    const std::string name = relative_name(source);
    if (!name.empty() && files.count(name))
    {
      ordinary->write(destination, read(source));
      return;
    }
    ordinary->copy_file(source, destination);
  }

  std::string PackagedFileSystem::create_directory(const std::string& path, bool parents)
  {
    return ordinary->create_directory(path, parents);
  }

  void PackagedFileSystem::remove_tree(const std::string& path)
  {
    ordinary->remove_tree(path);
  }

  void PackagedFileSystem::create_symlink(const std::string& source, const std::string& link)
  {
    ordinary->create_symlink(source, link);
  }

  bool PackagedFileSystem::is_symlink(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (!name.empty() && files.count(name)) return false;
    return ordinary->is_symlink(path);
  }

  std::string PackagedFileSystem::read_symlink(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (!name.empty() && files.count(name))
    {
      throw IOException("Packaged file is not a symlink: '" + path + "'");
    }
    return ordinary->read_symlink(path);
  }

  std::vector<DirectoryEntry> PackagedFileSystem::list_directory(const std::string& path)
  {
    if (std::filesystem::path(path).is_absolute()) return ordinary->list_directory(path);
    const std::string name = path == "." || path.empty() ? "" : relative_name(path);
    const bool packaged = directories.count(name) != 0;
    std::map<std::string, DirectoryEntry> entries;
    try
    {
      for (auto& entry : ordinary->list_directory(path))
      {
        entries.emplace(entry.name, std::move(entry));
      }
    }
    catch (const IOException&)
    {
      if (!packaged) throw;
    }
    if (packaged)
    {
      const auto add = [&](const std::string& child, FileSystemEntryType type)
      {
        if (parent_name(child) != name) return;
        DirectoryEntry entry;
        entry.name = std::filesystem::path(child).filename().string();
        entry.path = child;
        entry.type = type;
        entry.hidden = !entry.name.empty() && entry.name.front() == '.';
        entries.insert_or_assign(entry.name, std::move(entry));
      };
      for (const auto& child : directories)
      {
        if (!child.empty()) add(child, FileSystemEntryType::DIRECTORY);
      }
      for (const auto& child : files)
      {
        add(child, FileSystemEntryType::FILE);
      }
    }
    std::vector<DirectoryEntry> result;
    result.reserve(entries.size());
    for (auto& [entry_name, entry] : entries)
    {
      (void)entry_name;
      result.push_back(std::move(entry));
    }
    return result;
  }

  FileSystemStat PackagedFileSystem::stat(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (!name.empty() && files.count(name))
    {
      DirRootFileSystem packaged(root.string());
      return packaged.stat(name);
    }
    if (!name.empty() && directories.count(name))
    {
      return FileSystemStat{true, FileSystemEntryType::DIRECTORY, 0, 0};
    }
    return ordinary->stat(path);
  }

  bool PackagedFileSystem::exists(const std::string& path)
  {
    return stat(path).exists;
  }

  bool PackagedFileSystem::is_file(const std::string& path)
  {
    const auto entry = stat(path);
    return entry.exists && entry.type == FileSystemEntryType::FILE;
  }

  bool PackagedFileSystem::is_directory(const std::string& path)
  {
    const auto entry = stat(path);
    return entry.exists && entry.type == FileSystemEntryType::DIRECTORY;
  }

  std::string PackagedFileSystem::absolute_path(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (!name.empty() && (files.count(name) || directories.count(name)))
    {
      return (root / name).lexically_normal().string();
    }
    return ordinary->absolute_path(path);
  }

  std::string PackagedFileSystem::current_directory()
  {
    return ordinary->current_directory();
  }

  std::string PackagedFileSystem::home_directory()
  {
    return ordinary->home_directory();
  }

  std::string PackagedFileSystem::tmp_dir()
  {
    return ordinary->tmp_dir();
  }
} // namespace Roo
