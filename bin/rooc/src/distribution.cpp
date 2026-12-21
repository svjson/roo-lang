#include <algorithm>
#include <filesystem>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include <roo/exception.h>
#include <roo/form.h>
#include <roo/reader.h>

#include <rooc/distribution.h>

namespace Rooc
{
  namespace
  {
    using Fields = std::map<std::string, Roo::sptr_ast_node>;

    std::string keyword(const Roo::sptr_ast_node& form, const std::string& context)
    {
      if (form->get_type() != Roo::Form::KEYWORD)
      {
        throw Roo::RooException("Expected keyword for " + context + ".");
      }
      return form->as<Roo::AST::Keyword>().get_identifier();
    }

    std::string string(const Roo::sptr_ast_node& form, const std::string& context)
    {
      if (form->get_type() != Roo::Form::STRING)
      {
        throw Roo::RooException("Expected string for " + context + ".");
      }
      return form->as<Roo::AST::String>().value;
    }

    bool boolean(const Roo::sptr_ast_node& form, const std::string& context)
    {
      if (form->get_type() == Roo::Form::BOOLEAN)
      {
        return form->as<Roo::AST::Boolean>().value;
      }
      if (form->get_type() == Roo::Form::SYMBOL)
      {
        const auto& symbol = form->as<Roo::AST::Symbol>();
        if (!symbol.is_qualified() && symbol.get_identifier() == "true") return true;
        if (!symbol.is_qualified() && symbol.get_identifier() == "false") return false;
      }
      throw Roo::RooException(context + " must be Boolean.");
    }

    Fields fields(const Roo::sptr_ast_node& form, const std::string& context)
    {
      if (form->get_type() != Roo::Form::MAP)
      {
        throw Roo::RooException("Expected map for " + context + ".");
      }
      const auto& children = form->get_children();
      if (children.size() % 2 != 0)
      {
        throw Roo::RooException("Uneven map for " + context + ".");
      }
      Fields result;
      for (std::size_t i = 0; i < children.size(); i += 2)
      {
        auto name = keyword(children[i], context + " field");
        if (!result.emplace(name, children[i + 1]).second)
        {
          throw Roo::RooException("Duplicate :" + name + " in " + context + ".");
        }
      }
      return result;
    }

    const Roo::sptr_ast_node& required(const Fields& values,
                                       const std::string& name,
                                       const std::string& context)
    {
      const auto found = values.find(name);
      if (found == values.end())
      {
        throw Roo::RooException("Missing :" + name + " in " + context + ".");
      }
      return found->second;
    }

    void known_fields(const Fields& values,
                      const std::set<std::string>& names,
                      const std::string& context)
    {
      for (const auto& [name, form] : values)
      {
        (void)form;
        if (!names.count(name))
        {
          throw Roo::RooException("Unknown :" + name + " in " + context + ".");
        }
      }
    }

    bool within(const std::filesystem::path& path, const std::filesystem::path& root)
    {
      auto part = path.begin();
      for (auto base = root.begin(); base != root.end(); ++base, ++part)
      {
        if (part == path.end() || *part != *base)
        {
          return false;
        }
      }
      return true;
    }

    std::filesystem::path package_path(const std::filesystem::path& root,
                                       const std::string& value,
                                       const std::string& context)
    {
      const std::filesystem::path relative(value);
      if (relative.empty() || relative.is_absolute())
      {
        throw Roo::RooException(context + " must be a nonempty package-relative path.");
      }
      const auto lexical = (root / relative).lexically_normal();
      if (!within(lexical, root))
      {
        throw Roo::RooException(context + " escapes the package: " + value);
      }
      auto component = root;
      for (const auto& part : lexical.lexically_relative(root))
      {
        component /= part;
        if (std::filesystem::is_symlink(std::filesystem::symlink_status(component)))
        {
          throw Roo::RooException(context + " contains a symlink: " + value);
        }
      }
      const auto resolved = std::filesystem::weakly_canonical(lexical);
      if (!within(resolved, root))
      {
        throw Roo::RooException(context + " escapes the package: " + value);
      }
      return resolved;
    }

    std::filesystem::path destination_path(const std::string& value,
                                           const std::string& context)
    {
      const std::filesystem::path raw(value);
      const auto path = raw.lexically_normal();
      if (raw.empty() || raw.is_absolute() || path.empty() || *path.begin() == "..")
      {
        throw Roo::RooException(context + " must be a distribution-relative path.");
      }
      return path;
    }

    void select_resource(std::map<std::filesystem::path, DistributionResource>& selected,
                         const std::filesystem::path& source,
                         const std::filesystem::path& destination,
                         ResourceStorage storage)
    {
      if (std::filesystem::is_symlink(std::filesystem::symlink_status(source)) ||
          !std::filesystem::is_regular_file(source))
      {
        throw Roo::RooException("Distribution resource is not a regular file: " +
                                source.string());
      }
      if (destination == "." || within(destination, ".rooc-distribution") ||
          within(destination, ".rooc-resources") ||
          within(destination, "bin") || within(destination, "lib") ||
          within(destination, "share/roo/pkg") || within("share/roo/pkg", destination))
      {
        throw Roo::RooException("Distribution resource destination is reserved: " +
                                destination.string());
      }
      for (auto it = selected.begin(); it != selected.end();)
      {
        if (it->second.source == source)
        {
          it = selected.erase(it);
        }
        else
        {
          ++it;
        }
      }
      selected[destination] = {source, destination, storage};
    }

    void apply_resources(std::map<std::filesystem::path, DistributionResource>& selected,
                         const Roo::sptr_ast_node& list,
                         const std::filesystem::path& root,
                         const std::filesystem::path& output,
                         const std::string& context)
    {
      if (list->get_type() != Roo::Form::VECTOR)
      {
        throw Roo::RooException("Expected vector for " + context + " :resources.");
      }
      for (const auto& entry : list->get_children())
      {
        const auto rule = fields(entry, context + " resource");
        known_fields(rule,
                     {"path", "destination", "storage", "exclude"},
                     context + " resource");
        const auto source = package_path(
          root,
          string(required(rule, "path", context + " resource"), context + " resource :path"),
          context + " resource :path");
        if (!std::filesystem::exists(source))
        {
          throw Roo::RooException("Distribution resource path is missing: " +
                                  source.string());
        }
        bool exclude = false;
        if (const auto found = rule.find("exclude"); found != rule.end())
        {
          exclude = boolean(found->second, context + " resource :exclude");
        }
        if (exclude)
        {
          if (rule.count("storage") || rule.count("destination"))
          {
            throw Roo::RooException("Excluded resource cannot set storage or destination.");
          }
          for (auto it = selected.begin(); it != selected.end();)
          {
            if (within(it->second.source, source))
            {
              it = selected.erase(it);
            }
            else
            {
              ++it;
            }
          }
          continue;
        }
        const auto storage_name = keyword(required(rule, "storage", context + " resource"),
                                          context + " resource :storage");
        if (storage_name != "disk" && storage_name != "native")
        {
          throw Roo::RooException("Unsupported resource storage in " + context + ": " +
                                  storage_name);
        }
        const auto storage =
          storage_name == "disk" ? ResourceStorage::DISK : ResourceStorage::NATIVE;
        if (within(source, output) ||
            (std::filesystem::is_directory(source) && within(output, source)))
        {
          throw Roo::RooException("Distribution output overlaps selected resources: " +
                                  source.string());
        }
        const auto target = rule.count("destination")
                              ? destination_path(string(rule.at("destination"),
                                                        context + " resource :destination"),
                                                 context + " resource :destination")
                              : std::filesystem::relative(source, root);
        if (std::filesystem::is_regular_file(source))
        {
          select_resource(selected, source, target, storage);
        }
        else if (std::filesystem::is_directory(source))
        {
          bool found_file = false;
          for (const auto& child : std::filesystem::recursive_directory_iterator(source))
          {
            if (child.is_symlink())
            {
              throw Roo::RooException("Distribution resource is a symlink: " +
                                      child.path().string());
            }
            if (child.is_regular_file())
            {
              found_file = true;
              select_resource(selected,
                              child.path(),
                              target / std::filesystem::relative(child.path(), source),
                              storage);
            }
          }
          if (!found_file)
          {
            throw Roo::RooException("Distribution resource directory is empty: " +
                                    source.string());
          }
        }
        else
        {
          throw Roo::RooException("Distribution resource is not a file or directory: " +
                                  source.string());
        }
      }
    }

    Distribution parse_profile(const std::string& name,
                               const Fields& values,
                               const std::filesystem::path& root,
                               const std::string& platform)
    {
      const std::string context = "rooc profile :" + name;
      known_fields(values, {"build-type", "artifact", "output-dir", "resources", "platforms"}, context);
      Fields overrides;
      if (const auto found = values.find("platforms"); found != values.end())
      {
        const auto platforms = fields(found->second, context + " :platforms");
        for (const auto& [target, form] : platforms)
        {
          const auto candidate = fields(form, context + " platform :" + target);
          known_fields(candidate,
                       {"build-type", "artifact", "output-dir", "resources"},
                       context + " platform :" + target);
          if (target == platform) overrides = candidate;
        }
      }
      const auto effective = [&](const std::string& field) -> const Roo::sptr_ast_node&
      {
        if (const auto found = overrides.find(field); found != overrides.end())
        {
          return found->second;
        }
        return required(values, field, context);
      };
      Distribution result;
      result.profile = name;
      std::string build_type = "release";
      if (overrides.count("build-type") || values.count("build-type"))
      {
        build_type = keyword(effective("build-type"), context + " :build-type");
      }
      if (build_type != "release" && build_type != "debug")
      {
        throw Roo::RooException("Unsupported build type in " + context + ": " + build_type);
      }
      result.build_type = build_type == "release" ? "Release" : "Debug";
      if (overrides.count("artifact") || values.count("artifact"))
      {
        const std::string artifact = keyword(effective("artifact"), context + " :artifact");
        if (artifact == "shared-library")
        {
          result.artifact = Artifact::SHARED_LIBRARY;
        }
        else if (artifact != "executable")
        {
          throw Roo::RooException("Unsupported artifact in " + context + ": " + artifact);
        }
      }
      result.output_dir =
        package_path(root,
                     string(effective("output-dir"), context + " :output-dir"),
                     context + " :output-dir");
      if (result.output_dir == root)
      {
        throw Roo::RooException("Distribution output cannot be the package root.");
      }
      std::map<std::filesystem::path, DistributionResource> selected;
      apply_resources(selected,
                      required(values, "resources", context),
                      root,
                      result.output_dir,
                      context);
      if (const auto found = overrides.find("resources"); found != overrides.end())
      {
        apply_resources(selected,
                        found->second,
                        root,
                        result.output_dir,
                        context + " platform :" + platform);
      }
      std::filesystem::path previous;
      for (const auto& [destination, resource] : selected)
      {
        if (!previous.empty() && within(destination, previous))
        {
          throw Roo::RooException("Distribution resource paths overlap: " +
                                  previous.string() + " and " + destination.string());
        }
        result.resources.push_back(resource);
        previous = destination;
      }
      return result;
    }
  } // namespace

  std::optional<Distribution> plan_distribution(const Options& options,
                                                const Roo::Package::LoadPlan& plan)
  {
    const auto root = std::filesystem::canonical(options.package_dir);
    const auto package =
      std::find_if(plan.packages.begin(),
                   plan.packages.end(),
                   [&](const auto& info)
                   { return std::filesystem::canonical(info.package_root) == root; });
    if (package == plan.packages.end())
    {
      throw Roo::RooException("Root package missing from resolved plan.");
    }
    const auto config = package->config.find("rooc");
    if (config == package->config.end())
    {
      if (!options.profile.empty())
      {
        throw Roo::RooException("Package has no rooc profiles.");
      }
      return std::nullopt;
    }
    Roo::Reader reader;
    auto forms = reader.read_sexps(config->second);
    if (forms.size() != 1)
    {
      throw Roo::RooException("rooc package config must be one map.");
    }
    const auto settings = fields(forms.front(), "rooc package config");
    known_fields(settings, {"profiles"}, "rooc package config");
    const auto profiles =
      fields(required(settings, "profiles", "rooc package config"), "rooc profiles");
    if (profiles.empty())
    {
      throw Roo::RooException("rooc package config has no profiles.");
    }
    if (options.profile.empty() && profiles.size() != 1)
    {
      throw Roo::RooException("Multiple rooc profiles; select one with --profile.");
    }
    const std::string name =
      options.profile.empty() ? profiles.begin()->first : options.profile;
    const auto found = profiles.find(name);
    if (found == profiles.end())
    {
      throw Roo::RooException("Unknown rooc profile :" + name + ".");
    }
    auto selected =
      parse_profile(name, fields(found->second, "rooc profile :" + name), root,
                    target_platform(options));
    const auto build_dir = std::filesystem::weakly_canonical(options.build_dir);
    if (within(selected.output_dir, build_dir) || within(build_dir, selected.output_dir))
    {
      throw Roo::RooException("Distribution output overlaps the compiler build directory.");
    }
    return selected;
  }
} // namespace Rooc
