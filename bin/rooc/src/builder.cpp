#include <chrono>
#include <cstdlib>
#include <fstream>
#include <filesystem>
#include <string>

#include <roo/exception.h>

#include <rooc/builder.h>

namespace Rooc
{
  namespace
  {
    std::string cmake_path(const std::filesystem::path& path)
    {
      return path.lexically_normal().generic_string();
    }

    std::string shell_arg(const std::string& value)
    {
      std::string result = "\"";
      for (const char c : value)
      {
        if (c == '"' || c == '\\' || c == '$' || c == '`')
        {
          result += '\\';
        }
        result += c;
      }
      result += "\"";
      return result;
    }

    bool within(const std::filesystem::path& path, const std::filesystem::path& root)
    {
      auto part = path.begin();
      for (auto base = root.begin(); base != root.end(); ++base, ++part)
      {
        if (part == path.end() || *part != *base) return false;
      }
      return true;
    }

    std::filesystem::path unused_sibling(const std::filesystem::path& path,
                                         const std::string& role)
    {
      const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
      for (int attempt = 0; attempt < 100; ++attempt)
      {
        auto candidate = path.parent_path() /
          ("." + path.filename().string() + "." + role + "-" +
           std::to_string(stamp) + "-" + std::to_string(attempt));
        if (!std::filesystem::exists(candidate)) return candidate;
      }
      throw Roo::RooException("Could not find a free distribution staging path.");
    }

    void run_command(const std::string& command);

    void install_distribution(const Options& options,
                              const GeneratedProject& project,
                              const std::filesystem::path& cmake_build_dir)
    {
      const auto& distribution = *project.distribution;
      const auto output = distribution.output_dir;
      const auto build_dir = std::filesystem::weakly_canonical(options.build_dir);
      if (within(output, build_dir) || within(build_dir, output))
      {
        throw Roo::RooException("Distribution output overlaps the compiler build directory.");
      }
      const auto marker = output / ".rooc-distribution";
      if (std::filesystem::exists(output) && !std::filesystem::is_regular_file(marker))
      {
        throw Roo::RooException("Distribution output exists without a rooc marker: " +
                                output.string());
      }
      std::filesystem::create_directories(output.parent_path());
      const auto staging = unused_sibling(output, "staging");
      std::filesystem::create_directory(staging);
      try
      {
        const std::string install =
          "cmake --install " + shell_arg(cmake_path(cmake_build_dir)) +
          " --config " + shell_arg(distribution.build_type) +
          " --prefix " + shell_arg(cmake_path(staging));
        run_command(install);
        std::ofstream owned(staging / ".rooc-distribution");
        if (!owned)
        {
          throw Roo::RooException("Could not mark staged distribution.");
        }
        owned << distribution.profile << '\n';
        owned.close();
        if (!owned)
        {
          throw Roo::RooException("Could not finish staged distribution marker.");
        }
        std::ofstream resources(staging / ".rooc-resources", std::ios::binary);
        if (!resources)
        {
          throw Roo::RooException("Could not create distribution resource list.");
        }
        for (const auto& resource : distribution.resources)
        {
          if (resource.storage == ResourceStorage::DISK)
          {
            resources << resource.path.generic_string() << '\0';
          }
        }
        resources.close();
        if (!resources)
        {
          throw Roo::RooException("Could not finish distribution resource list.");
        }
        if (std::filesystem::exists(output))
        {
          const auto backup = unused_sibling(output, "backup");
          std::filesystem::rename(output, backup);
          try
          {
            std::filesystem::rename(staging, output);
          }
          catch (...)
          {
            std::filesystem::rename(backup, output);
            throw;
          }
          std::filesystem::remove_all(backup);
        }
        else
        {
          std::filesystem::rename(staging, output);
        }
      }
      catch (...)
      {
        std::filesystem::remove_all(staging);
        throw;
      }
    }

    void run_command(const std::string& command)
    {
      const int status = std::system(command.c_str());
      if (status != 0)
      {
        throw Roo::RooException("Command failed: " + command);
      }
    }
  } // namespace

  void build_project(const Options& options, const GeneratedProject& project)
  {
    const bool android = options.target == "android-arm64";
    if (android)
    {
      if (!project.distribution ||
          project.distribution->artifact != Artifact::SHARED_LIBRARY)
      {
        throw Roo::RooException("Android application artifact must be a shared library.");
      }
      if (!std::filesystem::is_regular_file(options.toolchain) ||
          !std::filesystem::is_regular_file(options.roo_sdk / "lib/libroo.so"))
      {
        throw Roo::RooException("Android toolchain or Roo SDK is missing.");
      }
    }
    const auto cmake_build_dir = options.build_dir / "build";
    const std::string build_type =
      project.distribution ? project.distribution->build_type : "Release";
    std::string configure = "cmake -S " + shell_arg(cmake_path(options.build_dir)) +
                            " -B " + shell_arg(cmake_path(cmake_build_dir)) +
                            " -DCMAKE_BUILD_TYPE=" + shell_arg(build_type);
    if (android)
    {
      configure += " -DCMAKE_TOOLCHAIN_FILE=" +
                   shell_arg(cmake_path(std::filesystem::absolute(options.toolchain))) +
                   " -DANDROID_ABI=" + shell_arg("arm64-v8a") +
                   " -DANDROID_PLATFORM=" +
                   shell_arg("android-" + std::to_string(options.android_api)) +
                   " -DANDROID_STL=" + shell_arg("c++_shared") +
                   " -DCMAKE_PREFIX_PATH=" +
                   shell_arg(cmake_path(std::filesystem::absolute(options.roo_sdk))) +
                   " -DCMAKE_FIND_ROOT_PATH=" +
                   shell_arg(cmake_path(std::filesystem::absolute(options.roo_sdk))) +
                   " -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=" + shell_arg("ONLY");
    }
    const std::string build = "cmake --build " + shell_arg(cmake_path(cmake_build_dir)) +
                              " --config " + shell_arg(build_type) +
                              " --target " + shell_arg(project.target_name) +
                              (android ? " --parallel 1" : "");
    run_command(configure);
    run_command(build);
    if (project.distribution)
    {
      install_distribution(options, project, cmake_build_dir);
    }
  }
} // namespace Rooc
