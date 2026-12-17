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
#include <roo/io/read_stream.h>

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

  std::string PackagedFileSystem::resolve(const std::string& path) const
  {
    const std::string name = relative_name(path);
    if (!name.empty() && (files.count(name) || directories.count(name)))
    {
      return (root / name).lexically_normal().string();
    }
    return path;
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

  std::unique_ptr<ReadStream> PackagedFileSystem::open_read(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (!name.empty() && files.count(name))
    {
      DirRootFileSystem distribution(root.string());
      try
      {
        return distribution.open_read(name);
      }
      catch (const IOException&)
      {
        throw IOException("Could not open packaged file: '" + path + "'");
      }
    }
    return ordinary->open_read(path);
  }

  void PackagedFileSystem::write(const std::string& path, const std::string& contents)
  {
    ordinary->write(resolve(path), contents);
  }

  void PackagedFileSystem::write_atomically(const std::string& path,
                                            const std::string& contents)
  {
    ordinary->write_atomically(resolve(path), contents);
  }

  void PackagedFileSystem::copy_file(const std::string& source,
                                     const std::string& destination)
  {
    ordinary->copy_file(resolve(source), resolve(destination));
  }

  std::string PackagedFileSystem::create_directory(const std::string& path, bool parents)
  {
    return ordinary->create_directory(resolve(path), parents);
  }

  void PackagedFileSystem::remove_tree(const std::string& path)
  {
    ordinary->remove_tree(resolve(path));
  }

  void PackagedFileSystem::create_symlink(const std::string& source, const std::string& link)
  {
    ordinary->create_symlink(resolve(source), resolve(link));
  }

  bool PackagedFileSystem::is_symlink(const std::string& path)
  {
    return ordinary->is_symlink(resolve(path));
  }

  std::string PackagedFileSystem::read_symlink(const std::string& path)
  {
    return ordinary->read_symlink(resolve(path));
  }

  std::vector<DirectoryEntry> PackagedFileSystem::list_directory(const std::string& path)
  {
    if (std::filesystem::path(path).is_absolute()) return ordinary->list_directory(path);
    const std::filesystem::path normalized = std::filesystem::path(path).lexically_normal();
    const std::string name = path.empty() || normalized == "." ? "" : relative_name(path);
    if (name.empty() && !path.empty() && normalized != ".")
    {
      return ordinary->list_directory(path);
    }
    const bool packaged = directories.count(name) != 0;
    const bool packaged_exists = packaged && std::filesystem::is_directory(root / name);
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
      if (!packaged_exists) throw;
    }
    if (packaged)
    {
      const auto remove_shadow = [&](const std::string& child)
      {
        if (parent_name(child) != name) return;
        entries.erase(std::filesystem::path(child).filename().string());
      };
      for (const auto& child : directories)
      {
        if (!child.empty()) remove_shadow(child);
      }
      for (const auto& child : files)
      {
        remove_shadow(child);
      }
      if (packaged_exists)
      {
        DirRootFileSystem distribution(root.string());
        for (auto& entry : distribution.list_directory(name))
        {
          if (files.count(entry.path) || directories.count(entry.path))
          {
            entries.insert_or_assign(entry.name, std::move(entry));
          }
        }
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
    return ordinary->stat(resolve(path));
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
    return ordinary->absolute_path(resolve(path));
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
