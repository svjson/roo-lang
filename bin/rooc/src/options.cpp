#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#include <roo/exception.h>

#include <rooc/options.h>

namespace Rooc
{
  namespace
  {
    std::string host_platform()
    {
#if defined(_WIN32)
      return "windows";
#elif defined(__APPLE__)
      return "macos";
#elif defined(__linux__)
      return "linux";
#else
      throw Roo::RooException("Unsupported host platform.");
#endif
    }

    int parse_android_api(const std::string& value)
    {
      try
      {
        std::size_t end = 0;
        const int api = std::stoi(value, &end);
        if (end == value.size() && api > 0) return api;
      }
      catch (const std::exception&)
      {
      }
      throw Roo::RooException("Android API must be a positive integer.");
    }

    char path_separator()
    {
#if defined(_WIN32)
      return ';';
#else
      return ':';
#endif
    }

    std::filesystem::path absolute_normal_path(const std::filesystem::path& path)
    {
      std::error_code ec;
      auto absolute = std::filesystem::absolute(path, ec);
      if (ec)
      {
        return path.lexically_normal();
      }
      return absolute.lexically_normal();
    }

    std::filesystem::path resolve_executable_path(const char* argv0)
    {
      if (argv0 == nullptr || std::string(argv0).empty())
      {
        return {};
      }

      const std::filesystem::path raw_path(argv0);
      if (raw_path.has_parent_path())
      {
        return absolute_normal_path(raw_path);
      }

      const char* path_env = std::getenv("PATH");
      if (path_env != nullptr)
      {
        const std::string paths(path_env);
        size_t start = 0;
        while (start <= paths.size())
        {
          const size_t end = paths.find(path_separator(), start);
          const std::string entry =
            paths.substr(start, end == std::string::npos ? std::string::npos : end - start);
          if (!entry.empty())
          {
            const auto candidate = std::filesystem::path(entry) / raw_path;
            std::error_code ec;
            if (std::filesystem::exists(candidate, ec) && !ec)
            {
              return absolute_normal_path(candidate);
            }
          }
          if (end == std::string::npos)
          {
            break;
          }
          start = end + 1;
        }
      }

      return absolute_normal_path(raw_path);
    }
  } // namespace

  void print_usage()
  {
    std::cout << "Usage: rooc <generate|build> <package-dir> "
                 "[--build-dir <dir>] [--name <name>] [-p|--profile <name>] "
                 "[-R|--package-repository <dir>]... [--target <target>]\n";
  }

  void print_help()
  {
    std::cout << "rooc: generate and build a native Roo application project\n"
                 "Usage:\n"
                 "  rooc generate <package-dir> [--build-dir <dir>] [--name <name>] "
                 "[-p|--profile <name>] "
                 "[-R|--package-repository <dir>]... [--target <target>]\n"
                 "  rooc build <package-dir> [--build-dir <dir>] [--name <name>] "
                 "[-p|--profile <name>] "
                 "[-R|--package-repository <dir>]... [--target <target>]\n"
                 "  rooc --help\n"
                 "  rooc --version\n"
                 "\n"
                 "Options:\n"
                 "  -p, --profile <name>\n"
                 "      Select a named build profile from package.edn.\n"
                 "  -R, --package-repository <dir>\n"
                 "      Search this versioned package repository before sibling packages "
                 "and the user-local repository. Repeatable.\n"
                 "  --target <target>\n"
                 "      Build for the host by default, or select android-arm64.\n"
                 "  --roo-sdk <dir>\n"
                 "      Roo target SDK root for cross-building.\n"
                 "  --toolchain <file>\n"
                 "      CMake toolchain file for cross-building.\n"
                 "  --android-api <level>\n"
                 "      Android API level for the target.\n"
                 "  --native-repository <dir>\n"
                 "      Find target native package libraries here. Repeatable.\n";
  }

  void print_version()
  {
    std::cout << "rooc " << ROO_VERSION << "\n";
  }

  std::string target_platform(const Options& options)
  {
    if (options.target.empty() || options.target == host_platform())
    {
      return host_platform();
    }
    if (options.target == "android-arm64") return "android";
    throw Roo::RooException("Unsupported build target: " + options.target);
  }

  Options parse_args(int argc, char** argv)
  {
    Options options;
    options.executable_path = resolve_executable_path(argc > 0 ? argv[0] : nullptr);

    if (argc <= 1)
    {
      throw Roo::RooException("No command provided.");
    }

    for (int i = 1; i < argc; ++i)
    {
      const std::string arg = argv[i];
      if (arg == "-h" || arg == "--help")
      {
        print_help();
        std::exit(0);
      }
      if (arg == "--version")
      {
        print_version();
        std::exit(0);
      }

      if (options.command.empty())
      {
        options.command = arg;
        continue;
      }

      if (arg == "--build-dir")
      {
        if (i + 1 >= argc)
        {
          throw Roo::RooException("Missing value for --build-dir.");
        }
        options.build_dir = argv[++i];
        continue;
      }
      if (arg.rfind("--build-dir=", 0) == 0)
      {
        options.build_dir = arg.substr(std::string("--build-dir=").size());
        continue;
      }

      if (arg == "--name")
      {
        if (i + 1 >= argc)
        {
          throw Roo::RooException("Missing value for --name.");
        }
        options.target_name = argv[++i];
        continue;
      }
      if (arg.rfind("--name=", 0) == 0)
      {
        options.target_name = arg.substr(std::string("--name=").size());
        continue;
      }

      if (arg == "-p" || arg == "--profile")
      {
        if (i + 1 >= argc)
        {
          throw Roo::RooException("Missing value for --profile.");
        }
        options.profile = argv[++i];
        if (options.profile.empty())
        {
          throw Roo::RooException("Profile name must not be empty.");
        }
        continue;
      }
      if (arg.rfind("--profile=", 0) == 0)
      {
        options.profile = arg.substr(std::string("--profile=").size());
        if (options.profile.empty())
        {
          throw Roo::RooException("Profile name must not be empty.");
        }
        continue;
      }

      if (arg == "--target" || arg == "--roo-sdk" || arg == "--toolchain" ||
          arg == "--android-api" || arg == "--native-repository")
      {
        if (i + 1 >= argc || argv[i + 1][0] == '-')
        {
          throw Roo::RooException("Missing value for " + arg + ".");
        }
        const std::string value = argv[++i];
        if (arg == "--target") options.target = value;
        else if (arg == "--roo-sdk") options.roo_sdk = value;
        else if (arg == "--toolchain") options.toolchain = value;
        else if (arg == "--android-api") options.android_api = parse_android_api(value);
        else options.native_repository_roots.push_back(value);
        continue;
      }
      if (arg.rfind("--target=", 0) == 0)
      {
        options.target = arg.substr(9);
        continue;
      }
      if (arg.rfind("--roo-sdk=", 0) == 0)
      {
        options.roo_sdk = arg.substr(10);
        continue;
      }
      if (arg.rfind("--toolchain=", 0) == 0)
      {
        options.toolchain = arg.substr(12);
        continue;
      }
      if (arg.rfind("--android-api=", 0) == 0)
      {
        options.android_api = parse_android_api(arg.substr(14));
        continue;
      }
      if (arg.rfind("--native-repository=", 0) == 0)
      {
        options.native_repository_roots.push_back(arg.substr(20));
        continue;
      }

      if (arg == "-R" || arg == "--package-repository")
      {
        if (i + 1 >= argc)
        {
          throw Roo::RooException("Missing value for --package-repository.");
        }
        options.package_repository_roots.push_back(argv[++i]);
        continue;
      }
      if (arg.rfind("--package-repository=", 0) == 0)
      {
        options.package_repository_roots.push_back(
          arg.substr(std::string("--package-repository=").size()));
        continue;
      }

      if (!arg.empty() && arg.front() == '-')
      {
        throw Roo::RooException("Unknown option: " + arg);
      }

      if (!options.package_dir.empty())
      {
        throw Roo::RooException("Expected only one package directory.");
      }
      options.package_dir = arg;
    }

    if (options.command != "generate" && options.command != "build")
    {
      throw Roo::RooException("Unknown command: " + options.command);
    }
    if (options.package_dir.empty())
    {
      throw Roo::RooException("No package directory provided.");
    }
    if (options.build_dir.empty())
    {
      options.build_dir = ".rooc";
    }

    (void)target_platform(options);
    if (options.target == "android-arm64" &&
        (options.roo_sdk.empty() || options.toolchain.empty() || options.android_api == 0))
    {
      throw Roo::RooException(
        "Android cross-build requires --roo-sdk, --toolchain, and --android-api.");
    }

    return options;
  }
} // namespace Rooc
