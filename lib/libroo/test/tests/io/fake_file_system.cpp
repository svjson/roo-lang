#include "fake_file_system.h"

#include <filesystem>

#include <roo/exception.h>

namespace RooTest
{
  namespace
  {
    std::string normalize(const std::string& path)
    {
      auto normalized = std::filesystem::path(path).lexically_normal();
      if (normalized != normalized.root_path() && normalized.filename().empty())
      {
        normalized = normalized.parent_path();
      }
      return normalized.generic_string();
    }

    std::string rooted(const std::string& path)
    {
      return normalize((std::filesystem::path("/fake") / path).generic_string());
    }
  } // namespace

  std::string FakeFileSystem::resolve(const std::string& path, bool follow_final) const
  {
    std::string resolved = rooted(path);
    for (unsigned links = 0; links < 40; ++links)
    {
      std::filesystem::path prefix;
      bool followed = false;
      for (const auto& component : std::filesystem::path(resolved))
      {
        prefix /= component;
        const auto name = prefix.generic_string();
        if (!follow_final && name == resolved) break;
        const auto link = fs_symlinks.find(name);
        if (link != fs_symlinks.end())
        {
          resolved = rooted(link->second + resolved.substr(name.size()));
          followed = true;
          break;
        }
      }
      if (!followed) return resolved;
    }
    throw Roo::IOException("Too many symbolic links: '" + path + "'");
  }

  void FakeFileSystem::ensure_parent(const std::string& path)
  {
    const auto parent = std::filesystem::path(path).parent_path().generic_string();
    if (parent.empty() || fs_directories.count(parent)) return;
    if (fs_contents.count(parent) || fs_symlinks.count(parent))
    {
      throw Roo::IOException("Not a directory: '" + parent + "'");
    }
    if (parent != path) ensure_parent(parent);
    fs_directories.insert(parent);
  }

  const std::string FakeFileSystem::read(const std::string& file_name)
  {
    const auto file = fs_contents.find(resolve(file_name));
    if (file == fs_contents.end())
    {
      throw Roo::IOException("File not found: '" + file_name + "'");
    }
    return file->second;
  }

  void FakeFileSystem::add_file(const std::string& file_name,
                                const std::string& file_contents)
  {
    const auto path = resolve(file_name);
    if (fs_directories.count(path))
    {
      throw Roo::IOException("Is a directory: '" + file_name + "'");
    }
    ensure_parent(path);
    fs_contents.emplace(path, file_contents);
  }

  bool FakeFileSystem::has_file(const std::string& file_name) const
  {
    return fs_contents.count(resolve(file_name)) > 0;
  }

  const std::string& FakeFileSystem::get_file(const std::string& file_name) const
  {
    return fs_contents.at(resolve(file_name));
  }

  void FakeFileSystem::write(const std::string& file_name, const std::string& contents)
  {
    const auto path = resolve(file_name);
    if (fs_directories.count(path))
    {
      throw Roo::IOException("Is a directory: '" + file_name + "'");
    }
    ensure_parent(path);
    fs_contents[path] = contents;
  }

  void FakeFileSystem::write_atomically(const std::string& file_name,
                                        const std::string& contents)
  {
    write(file_name, contents);
  }

  void FakeFileSystem::copy_file(const std::string& source, const std::string& destination)
  {
    write(destination, read(source));
  }

  std::string FakeFileSystem::create_directory(const std::string& path, bool create_parents)
  {
    if (path.empty())
    {
      throw Roo::IOException("Cannot create directory: empty path.");
    }
    if (path.find('\0') != std::string::npos)
    {
      throw Roo::IOException("Cannot create directory: invalid path.");
    }
    const auto target = resolve(path, false);
    if (fs_contents.count(target) || fs_symlinks.count(target) || fs_directories.count(target))
    {
      throw Roo::IOException("Cannot create directory '" + path + "': the path already exists.");
    }
    const auto parent = std::filesystem::path(target).parent_path().generic_string();
    if (create_parents) ensure_parent(target);
    if (!fs_directories.count(parent))
    {
      throw Roo::IOException("Cannot create directory '" + path +
                             "': its parent is not an existing directory.");
    }
    fs_directories.insert(target);
    return target;
  }

  void FakeFileSystem::remove_tree(const std::string& path)
  {
    const auto target = resolve(path, false);
    if (fs_symlinks.erase(target)) return;
    const auto prefix = target == "/" ? target : target + "/";
    const auto contains = [&](const std::string& entry)
    { return entry == target || entry.rfind(prefix, 0) == 0; };
    for (auto it = fs_contents.begin(); it != fs_contents.end();)
    {
      if (contains(it->first)) it = fs_contents.erase(it);
      else ++it;
    }
    for (auto it = fs_symlinks.begin(); it != fs_symlinks.end();)
    {
      if (contains(it->first)) it = fs_symlinks.erase(it);
      else ++it;
    }
    for (auto it = fs_directories.begin(); it != fs_directories.end();)
    {
      if (contains(*it)) it = fs_directories.erase(it);
      else ++it;
    }
  }

  void FakeFileSystem::create_symlink(const std::string& source, const std::string& link)
  {
    const auto path = resolve(link, false);
    if (fs_contents.count(path) || fs_directories.count(path) || fs_symlinks.count(path))
    {
      throw Roo::IOException("Path already exists: '" + link + "'");
    }
    ensure_parent(path);
    fs_symlinks[path] = normalize(source);
  }

  bool FakeFileSystem::is_symlink(const std::string& path)
  {
    return fs_symlinks.count(resolve(path, false)) > 0;
  }

  std::string FakeFileSystem::read_symlink(const std::string& path)
  {
    return fs_symlinks.at(resolve(path, false));
  }

  std::vector<Roo::DirectoryEntry> FakeFileSystem::list_directory(const std::string& path)
  {
    const auto directory = resolve(path);
    if (!fs_directories.count(directory))
    {
      throw Roo::IOException("Not a directory: '" + path + "'");
    }
    std::map<std::string, Roo::DirectoryEntry> entries;
    const auto add = [&](const std::string& child, Roo::FileSystemEntryType type, bool symlink)
    {
      const std::filesystem::path child_path(child);
      if (child == directory || child_path.parent_path().generic_string() != directory) return;
      Roo::DirectoryEntry entry;
      entry.name = child_path.filename().generic_string();
      entry.path = normalize((std::filesystem::path(path) / entry.name).generic_string());
      entry.type = type;
      entry.hidden = !entry.name.empty() && entry.name[0] == '.';
      entry.symlink = symlink;
      entries[entry.name] = entry;
    };
    for (const auto& child : fs_directories)
    {
      add(child, Roo::FileSystemEntryType::DIRECTORY, false);
    }
    for (const auto& [child, contents] : fs_contents)
    {
      add(child, Roo::FileSystemEntryType::FILE, false);
    }
    for (const auto& [child, target] : fs_symlinks)
    {
      add(child, Roo::FileSystemEntryType::OTHER, true);
    }
    std::vector<Roo::DirectoryEntry> result;
    for (const auto& [name, entry] : entries)
    {
      result.push_back(entry);
    }
    return result;
  }

  Roo::FileSystemStat FakeFileSystem::stat(const std::string& path)
  {
    const auto target = resolve(path);
    Roo::FileSystemStat result;
    const auto file = fs_contents.find(target);
    if (file != fs_contents.end())
    {
      result.exists = true;
      result.type = Roo::FileSystemEntryType::FILE;
      result.size = file->second.size();
    }
    else if (fs_directories.count(target))
    {
      result.exists = true;
      result.type = Roo::FileSystemEntryType::DIRECTORY;
    }
    return result;
  }

  bool FakeFileSystem::exists(const std::string& path)
  {
    return is_symlink(path) || stat(path).exists;
  }

  bool FakeFileSystem::is_file(const std::string& path)
  {
    return has_file(path);
  }

  bool FakeFileSystem::is_directory(const std::string& path)
  {
    return fs_directories.count(resolve(path)) > 0;
  }

  std::string FakeFileSystem::absolute_path(const std::string& path)
  {
    return rooted(path);
  }

  std::string FakeFileSystem::current_directory()
  {
    return "/fake";
  }

  std::string FakeFileSystem::home_directory()
  {
    return "/home/fake";
  }

  std::string FakeFileSystem::tmp_dir()
  {
    return "/tmp";
  }
} // namespace RooTest
