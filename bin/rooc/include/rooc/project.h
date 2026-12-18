#ifndef ROOC_PROJECT_H
#define ROOC_PROJECT_H

#include <optional>
#include <string>
#include <vector>

#include <roo-package/manifest.h>
#include <rooc/distribution.h>
#include <rooc/options.h>

namespace Rooc
{
  struct EmbeddedFile
  {
    std::string key;
    std::string source;
  };

  struct GeneratedProject
  {
    std::string target_name;
    Roo::Package::LoadPlan plan;
    std::vector<EmbeddedFile> files;
    std::optional<Distribution> distribution;
    std::vector<std::string> native_artifacts;
  };

  GeneratedProject prepare_project(const Options& options);
} // namespace Rooc

#endif
