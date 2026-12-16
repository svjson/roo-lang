#ifndef ROOC_LINUX_DISTRIBUTION_H
#define ROOC_LINUX_DISTRIBUTION_H

#include <filesystem>
#include <string>
#include <vector>

namespace Rooc
{
  void generate_linux_distribution_script(
    const std::filesystem::path& build_dir,
    const std::string& executable,
    const std::vector<std::filesystem::path>& native_modules);
} // namespace Rooc

#endif
