#include <dlfcn.h>

#include <iostream>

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
  void* symbol = dlsym(library, "roo_application_run");
  if (const char* error = dlerror())
  {
    std::cerr << error << '\n';
    dlclose(library);
    return 2;
  }

  using Entry = int (*)(int, char**);
  const int result = reinterpret_cast<Entry>(symbol)(argc - 1, argv + 1);
  if (dlclose(library) != 0)
  {
    std::cerr << dlerror() << '\n';
    return 2;
  }
  return result;
}
