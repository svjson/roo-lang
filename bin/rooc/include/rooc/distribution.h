#ifndef ROOC_DISTRIBUTION_H
#define ROOC_DISTRIBUTION_H

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include <roo-package/manifest.h>
#include <rooc/options.h>

namespace Rooc
{
  enum class ResourceStorage
  {
    DISK,
    NATIVE
  };

  enum class Artifact
  {
    EXECUTABLE,
    SHARED_LIBRARY
  };

  struct DistributionResource
  {
    std::filesystem::path source;
    std::filesystem::path path;
    ResourceStorage storage = ResourceStorage::DISK;
  };

  struct Distribution
  {
    std::string profile;
    std::string build_type;
    Artifact artifact = Artifact::EXECUTABLE;
    std::filesystem::path output_dir;
    std::vector<DistributionResource> resources;
  };

  std::optional<Distribution> plan_distribution(const Options& options,
                                                const Roo::Package::LoadPlan& plan);
} // namespace Rooc

#endif
