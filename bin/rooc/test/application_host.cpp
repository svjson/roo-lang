#include <dlfcn.h>

#include <memory>
#include <string>
#include <iostream>

#include <roo/io/dir_root_file_system.h>
#include <roo-package/runtime_environment.h>

int main(int argc, char** argv)
{
  if (argc < 2)
  {
    std::cerr << "Application library path required.\n";
    return 2;
  }

  void* library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
  if (!library)
  {
    std::cerr << dlerror() << '\n';
    return 2;
  }

  dlerror();
  const bool hosted = argc == 4 && std::string(argv[2]) == "--distribution";
  void* symbol = dlsym(library, hosted ? "roo_application_run_with_file_systems"
                                       : "roo_application_run");
  if (const char* error = dlerror())
  {
    std::cerr << error << '\n';
    dlclose(library);
    return 2;
  }

  int result;
  if (hosted)
  {
    Roo::Package::ApplicationFileSystems file_systems;
    file_systems.make_distribution = [root = std::string(argv[3])]()
    {
      return std::make_unique<Roo::DirRootFileSystem>(root);
    };
    using Entry = int (*)(int, char**, const Roo::Package::ApplicationFileSystems*);
    result = reinterpret_cast<Entry>(symbol)(1, argv + 1, &file_systems);
  }
  else
  {
    using Entry = int (*)(int, char**);
    result = reinterpret_cast<Entry>(symbol)(argc - 1, argv + 1);
  }
  if (dlclose(library) != 0)
  {
    std::cerr << dlerror() << '\n';
    return 2;
  }
  return result;
}
