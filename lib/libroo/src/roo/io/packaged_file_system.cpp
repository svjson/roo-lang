#include "roo/io/packaged_file_system.h"

#include <algorithm>
#include <filesystem>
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

    std::string storage_path(const std::string& path, bool distribution)
    {
      return distribution ? relative_name(path) : path;
    }
  } // namespace

  PackagedFileSystem::PackagedFileSystem(std::filesystem::path root,
                                         std::vector<std::string> files,
                                         std::unique_ptr<FileSystem> ordinary)
    : PackagedFileSystem(std::move(root), std::move(files), {}, std::move(ordinary))
  {
  }

  PackagedFileSystem::PackagedFileSystem(std::filesystem::path root,
                                         std::vector<std::string> disk_files,
                                         std::span<const EmbeddedFile> embedded_files,
                                         std::unique_ptr<FileSystem> ordinary)
    : PackagedFileSystem(std::make_unique<DirRootFileSystem>(root.string()),
                         std::move(disk_files), embedded_files, std::move(ordinary))
  {
  }

  PackagedFileSystem::PackagedFileSystem(std::unique_ptr<FileSystem> distribution,
                                         std::vector<std::string> disk_files,
                                         std::span<const EmbeddedFile> embedded_files,
                                         std::unique_ptr<FileSystem> ordinary)
    : distribution(std::move(distribution))
    , embedded(embedded_files)
    , ordinary(std::move(ordinary))
  {
    if (!this->distribution || !this->ordinary)
    {
      throw RooException("Packaged filesystem requires distribution and ordinary filesystems.");
    }
    directories.emplace("", Directory{});
    for (const auto& file : disk_files)
    {
      const std::string name = relative_name(file);
      if (name.empty())
      {
        throw RooException("Invalid packaged file path: '" + file + "'");
      }
      this->files.insert_or_assign(name, Resource{Storage::DISK});
      auto parent = parent_name(name);
      while (!parent.empty())
      {
        directories.emplace(parent, Directory{});
        parent = parent_name(parent);
      }
    }
    for (const auto& file : embedded_files)
    {
      const std::string name = relative_name(std::string(file.path));
      if (name.empty())
      {
        throw RooException("Invalid embedded resource path: '" + std::string(file.path) +
                           "'");
      }
      if (!files.emplace(name, Resource{Storage::EMBEDDED, file.contents.size()}).second)
      {
        throw RooException("Conflicting packaged resource path: '" + name + "'");
      }
      directories.at("").embedded = true;
      auto parent = parent_name(name);
      while (!parent.empty())
      {
        directories[parent].embedded = true;
        parent = parent_name(parent);
      }
    }
  }

  bool PackagedFileSystem::is_distribution_path(const std::string& path) const
  {
    const std::string name = relative_name(path);
    if (!name.empty() && (files.count(name) || directories.count(name)))
    {
      if (const auto file = files.find(name);
          file == files.end() || file->second.storage == Storage::DISK)
      {
        return true;
      }
    }
    return false;
  }

  FileSystem& PackagedFileSystem::storage_for(const std::string& path) const
  {
    return is_distribution_path(path) ? *distribution : *ordinary;
  }

  bool PackagedFileSystem::is_embedded_path(const std::string& path) const
  {
    if (std::filesystem::path(path).is_absolute()) return false;
    if (path.empty() || std::filesystem::path(path).lexically_normal() == ".")
    {
      return directories.at("").embedded;
    }
    const std::string name = relative_name(path);
    if (name.empty()) return false;
    if (const auto file = files.find(name); file != files.end())
    {
      return file->second.storage == Storage::EMBEDDED;
    }
    if (const auto directory = directories.find(name); directory != directories.end())
    {
      return directory->second.embedded;
    }
    return false;
  }

  const std::string PackagedFileSystem::read(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (const auto file = files.find(name); file != files.end())
    {
      if (file->second.storage == Storage::EMBEDDED) return embedded.read(name);
      return distribution->read(name);
    }
    return ordinary->read(path);
  }

  std::unique_ptr<ReadStream> PackagedFileSystem::open_read(const std::string& path)
  {
    const std::string name = relative_name(path);
    if (const auto file = files.find(name); file != files.end())
    {
      if (file->second.storage == Storage::EMBEDDED) return embedded.open_read(name);
      try
      {
        return distribution->open_read(name);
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
    if (is_embedded_path(path))
    {
      throw IOException("Cannot write embedded resource: '" + path + "'");
    }
    storage_for(path).write(storage_path(path, is_distribution_path(path)), contents);
  }

  void PackagedFileSystem::write_atomically(const std::string& path,
                                            const std::string& contents)
  {
    if (is_embedded_path(path))
    {
      throw IOException("Cannot write embedded resource: '" + path + "'");
    }
    storage_for(path).write_atomically(storage_path(path, is_distribution_path(path)), contents);
  }

  void PackagedFileSystem::copy_file(const std::string& source,
                                     const std::string& destination)
  {
    if (is_embedded_path(destination))
    {
      throw IOException("Cannot replace embedded resource: '" + destination + "'");
    }
    if (is_embedded_path(source))
    {
      const auto name = relative_name(source);
      if (const auto file = files.find(name);
          file == files.end() || file->second.storage != Storage::EMBEDDED)
      {
        throw IOException("Cannot copy embedded resource directory: '" + source + "'");
      }
      storage_for(destination).write(
        storage_path(destination, is_distribution_path(destination)), read(source));
      return;
    }
    FileSystem& source_storage = storage_for(source);
    FileSystem& destination_storage = storage_for(destination);
    if (&source_storage == &destination_storage)
    {
      source_storage.copy_file(storage_path(source, is_distribution_path(source)),
                               storage_path(destination, is_distribution_path(destination)));
    }
    else
    {
      destination_storage.write(
        storage_path(destination, is_distribution_path(destination)),
        source_storage.read(storage_path(source, is_distribution_path(source))));
    }
  }

  std::string PackagedFileSystem::create_directory(const std::string& path, bool parents)
  {
    if (is_embedded_path(path))
    {
      throw IOException("Cannot create embedded resource directory: '" + path + "'");
    }
    return storage_for(path).create_directory(
      storage_path(path, is_distribution_path(path)), parents);
  }

  void PackagedFileSystem::remove_tree(const std::string& path)
  {
    if (is_embedded_path(path))
    {
      throw IOException("Cannot remove embedded resource: '" + path + "'");
    }
    storage_for(path).remove_tree(storage_path(path, is_distribution_path(path)));
  }

  void PackagedFileSystem::create_symlink(const std::string& source, const std::string& link)
  {
    if (is_embedded_path(source) || is_embedded_path(link))
    {
      throw IOException("Cannot link an embedded resource: '" + link + "'");
    }
    FileSystem& source_storage = storage_for(source);
    FileSystem& link_storage = storage_for(link);
    link_storage.create_symlink(
      source_storage.absolute_path(storage_path(source, is_distribution_path(source))),
      storage_path(link, is_distribution_path(link)));
  }

  bool PackagedFileSystem::is_symlink(const std::string& path)
  {
    if (is_embedded_path(path)) return false;
    return storage_for(path).is_symlink(storage_path(path, is_distribution_path(path)));
  }

  std::string PackagedFileSystem::read_symlink(const std::string& path)
  {
    if (is_embedded_path(path))
    {
      throw IOException("Embedded resource is not a symlink: '" + path + "'");
    }
    return storage_for(path).read_symlink(storage_path(path, is_distribution_path(path)));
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
    const auto directory = directories.find(name);
    const bool packaged = directory != directories.end();
    const bool physical_exists = packaged && distribution->is_directory(name);
    const bool packaged_exists = physical_exists || (packaged && directory->second.embedded);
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
      for (const auto& [child, record] : directories)
      {
        (void)record;
        if (!child.empty()) remove_shadow(child);
      }
      for (const auto& [child, record] : files)
      {
        (void)record;
        remove_shadow(child);
      }
      if (physical_exists)
      {
        for (auto& entry : distribution->list_directory(name))
        {
          const auto file = files.find(entry.path);
          if ((file != files.end() && file->second.storage == Storage::DISK) ||
              directories.count(entry.path))
          {
            entries.insert_or_assign(entry.name, std::move(entry));
          }
        }
      }
      for (const auto& [child, record] : directories)
      {
        if (record.embedded && !child.empty() && parent_name(child) == name)
        {
          const auto entry_name = std::filesystem::path(child).filename().string();
          entries.insert_or_assign(entry_name,
                                   DirectoryEntry{entry_name,
                                                  child,
                                                  FileSystemEntryType::DIRECTORY,
                                                  entry_name.starts_with('.'),
                                                  false});
        }
      }
      for (const auto& [child, record] : files)
      {
        if (record.storage == Storage::EMBEDDED && parent_name(child) == name)
        {
          const auto entry_name = std::filesystem::path(child).filename().string();
          entries.insert_or_assign(entry_name,
                                   DirectoryEntry{entry_name,
                                                  child,
                                                  FileSystemEntryType::FILE,
                                                  entry_name.starts_with('.'),
                                                  false});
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
    if (std::filesystem::path(path).is_absolute()) return ordinary->stat(path);
    const std::string name = relative_name(path);
    if (const auto file = files.find(name);
        file != files.end() && file->second.storage == Storage::EMBEDDED)
    {
      return FileSystemStat{true, FileSystemEntryType::FILE, file->second.size};
    }
    if (const auto directory = directories.find(name);
        directory != directories.end() && directory->second.embedded &&
        !distribution->is_directory(name))
    {
      return FileSystemStat{true, FileSystemEntryType::DIRECTORY};
    }
    return storage_for(path).stat(storage_path(path, is_distribution_path(path)));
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
    if (is_embedded_path(path))
    {
      throw IOException("Embedded resource has no physical path: '" + path + "'");
    }
    return storage_for(path).absolute_path(storage_path(path, is_distribution_path(path)));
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
