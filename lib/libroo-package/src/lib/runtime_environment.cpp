#include <filesystem>
#include <utility>

#include <roo/exception.h>
#include <roo/host/object.h>
#include <roo/io/dir_root_file_system.h>
#include <roo/io/file_system_namespace_source.h>
#include <roo/runtime.h>

#include <roo-package/native_loader.h>
#include <roo-package/runtime_environment.h>

namespace Roo::Package
{
  namespace
  {
    const HostTypeRef APPLICATION_RUNTIME_SPEC_TYPE("roo-application-runtime-spec");
    NATIVE_ADAPTER(ApplicationRuntimeSpecAdapter, ApplicationRuntimeSpec);
    NATIVE_ADAPTER_IMPL(ApplicationRuntimeSpecAdapter,
                        ApplicationRuntimeSpec,
                        &APPLICATION_RUNTIME_SPEC_TYPE);

    RuntimeEnvironmentInputs make_inputs(const ApplicationRuntimeSpec& spec)
    {
      if (!spec.make_inputs)
      {
        throw RooException("Application runtime input factory must not be empty.");
      }
      return spec.make_inputs();
    }

    class ApplicationWorkerEnvironment final : public WorkerEnvironment
    {
     private:
      ApplicationRuntime application;

     public:
      explicit ApplicationWorkerEnvironment(const ApplicationRuntimeSpec& spec)
        : application(spec)
      {
      }

      Runtime& runtime() override { return application.runtime(); }
    };
  } // namespace

  struct ApplicationRuntime::Impl
  {
    RuntimeEnvironmentInputs inputs;
    LoadedNativePackages native_packages;
    Runtime instance;

    explicit Impl(const ApplicationRuntimeSpec& spec)
      : inputs(make_inputs(spec))
      , instance(inputs.file_system.get(), std::move(inputs.namespace_source))
    {
      instance.get_options() = spec.runtime_options;
      configure_runtime_namespace_roots(instance, spec.load_plan);
      native_packages = load_native_libraries(instance, spec.load_plan);
      load_autoloads(instance,
                     spec.load_plan,
                     spec.autoload_loader_namespace,
                     spec.autoload_source_name);
    }
  };

  sptr_val make_application_runtime_spec_value(
    std::shared_ptr<ApplicationRuntimeSpec> spec)
  {
    if (!spec)
    {
      throw RooException("Application runtime specification must not be null.");
    }
    return ApplicationRuntimeSpecAdapter::claim(
      std::make_unique<ApplicationRuntimeSpec>(*spec));
  }

  const ApplicationRuntimeSpec& application_runtime_spec_from_value(
    const sptr_val& value)
  {
    if (!value || value->type != Value::Type::NATIVE_OBJECT)
    {
      throw TypeError("Expected an application runtime specification.");
    }
    const auto adapter =
      std::dynamic_pointer_cast<ApplicationRuntimeSpecAdapter>(value->nobj());
    if (!adapter)
    {
      throw TypeError("Expected an application runtime specification.");
    }
    return adapter->get_object();
  }

  ApplicationRuntime::ApplicationRuntime(const ApplicationRuntimeSpec& spec)
    : impl(std::make_unique<Impl>(spec))
  {
  }

  ApplicationRuntime::~ApplicationRuntime() = default;

  Runtime& ApplicationRuntime::runtime()
  {
    return impl->instance;
  }

  WorkerEnvironmentFactory make_application_runtime_factory(ApplicationRuntimeSpec spec)
  {
    return [spec = std::move(spec)]()
    {
      return std::make_unique<ApplicationWorkerEnvironment>(spec);
    };
  }

  ApplicationRuntimeSpec make_directory_application_runtime_spec(
    LoadPlan plan,
    std::vector<std::string> extra_load_paths,
    RuntimeOptions options)
  {
    std::vector<std::string> load_paths = merge_load_paths(plan, extra_load_paths);
    const std::string working_directory = std::filesystem::current_path().string();
    RuntimeEnvironmentInputsFactory make_directory_inputs =
      [load_paths = std::move(load_paths), working_directory]()
    {
      RuntimeEnvironmentInputs inputs;
      inputs.file_system = std::make_unique<DirRootFileSystem>(working_directory);
      inputs.supporting_file_systems.push_back(
        std::make_unique<DirRootFileSystem>(load_paths));
      inputs.namespace_source =
        std::make_unique<FileSystemNamespaceSource>(
          inputs.supporting_file_systems.front().get());
      return inputs;
    };

    ApplicationRuntimeSpec spec;
    spec.load_plan = std::move(plan);
    spec.make_inputs = std::move(make_directory_inputs);
    spec.runtime_options = options;
    spec.resource_root = spec.load_plan.package_root;
    return spec;
  }
} // namespace Roo::Package
