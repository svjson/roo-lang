#ifndef ROOC_OPTIONS_H
#define ROOC_OPTIONS_H

#include <filesystem>
#include <string>
#include <vector>

namespace Rooc
{
  struct Options
  {
    std::filesystem::path executable_path;
    std::string command;
    std::filesystem::path package_dir;
    std::filesystem::path build_dir;
    std::string target_name;
    std::string profile;
    std::string target;
    std::filesystem::path roo_sdk;
    std::filesystem::path toolchain;
    int android_api = 0;
    std::vector<std::string> package_repository_roots;
    std::vector<std::string> native_repository_roots;
  };

  void print_usage();
  void print_help();
  void print_version();
  Options parse_args(int argc, char** argv);
  std::string target_platform(const Options& options);
} // namespace Rooc

#endif
