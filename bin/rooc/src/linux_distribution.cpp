#include "linux_distribution.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include <roo/exception.h>

namespace Rooc
{
  namespace
  {
    std::string cmake_escaped(const std::string& value)
    {
      std::string result;
      for (const char c : value)
      {
        if (c == '\\' || c == '"' || c == '$' || c == ';') result += '\\';
        result += c;
      }
      return result;
    }
  } // namespace

  void generate_linux_distribution_script(
    const std::filesystem::path& build_dir,
    const std::string& executable,
    bool shared_library,
    const std::vector<std::filesystem::path>& native_modules)
  {
    std::ostringstream script;
    script << "set(rooc_root \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}\")\n";
    if (!shared_library)
    {
      script << "set(rooc_executable \"${rooc_root}/bin/"
             << cmake_escaped(executable) << "\")\n";
    }
    script << "set(rooc_modules)\n";
    for (const auto& module : native_modules)
    {
      script << "list(APPEND rooc_modules \"${rooc_root}/"
             << cmake_escaped(module.generic_string()) << "\")\n";
    }
    script << R"cmake(
find_program(rooc_patchelf patchelf REQUIRED)
file(GLOB rooc_staged_libraries "${rooc_root}/lib/*.so*")
set(rooc_libraries)
foreach(rooc_library IN LISTS rooc_staged_libraries)
  if(NOT IS_SYMLINK "${rooc_library}")
    list(APPEND rooc_libraries "${rooc_library}")
  endif()
endforeach()

file(GET_RUNTIME_DEPENDENCIES
)cmake";
    if (!shared_library)
    {
      script << "  EXECUTABLES \"${rooc_executable}\"\n";
    }
    script << R"cmake(  LIBRARIES ${rooc_libraries}
  MODULES ${rooc_modules}
  RESOLVED_DEPENDENCIES_VAR rooc_dependencies
  UNRESOLVED_DEPENDENCIES_VAR rooc_unresolved
  CONFLICTING_DEPENDENCIES_PREFIX rooc_conflicting
  PRE_EXCLUDE_REGEXES
    "^ld-linux.*" "^libc[.]so" "^libm[.]so" "^libmvec[.]so"
    "^libpthread[.]so" "^libdl[.]so" "^librt[.]so"
    "^libresolv[.]so" "^libutil[.]so" "^libanl[.]so"
    "^libnss_.*" "^libBrokenLocale[.]so"
    "^libGL[.]so" "^libGLX.*" "^libEGL[.]so" "^libGLESv[0-9][.]so"
    "^libvulkan[.]so" "^libdrm[.]so" "^libgbm[.]so"
    "^libasound[.]so" "^libpulse[.]so" "^libpipewire-.*"
    "^libroo[.]so" "^libroo-package[.]so")
if(rooc_unresolved)
  message(FATAL_ERROR "Unresolved Linux distribution dependencies: ${rooc_unresolved}")
endif()
if(rooc_conflicting_FILENAMES)
  message(FATAL_ERROR "Conflicting Linux distribution dependencies: ${rooc_conflicting_FILENAMES}")
endif()

foreach(rooc_dependency IN LISTS rooc_dependencies)
  get_filename_component(rooc_name "${rooc_dependency}" NAME)
  set(rooc_destination "${rooc_root}/lib/${rooc_name}")
  if(EXISTS "${rooc_destination}")
    file(SHA256 "${rooc_dependency}" rooc_source_hash)
    file(SHA256 "${rooc_destination}" rooc_destination_hash)
    if(NOT rooc_source_hash STREQUAL rooc_destination_hash)
      message(FATAL_ERROR "Conflicting Linux distribution library: ${rooc_name}")
    endif()
  else()
    file(COPY "${rooc_dependency}" DESTINATION "${rooc_root}/lib"
      FOLLOW_SYMLINK_CHAIN)
  endif()
endforeach()

file(GLOB rooc_private_libraries "${rooc_root}/lib/*.so*")
foreach(rooc_library IN LISTS rooc_private_libraries)
  if(IS_SYMLINK "${rooc_library}")
    continue()
  endif()
  execute_process(
    COMMAND "${rooc_patchelf}" --set-rpath "$ORIGIN" "${rooc_library}"
    RESULT_VARIABLE rooc_result ERROR_VARIABLE rooc_error)
  if(NOT rooc_result EQUAL 0)
    message(FATAL_ERROR "Could not set runtime path for ${rooc_library}: ${rooc_error}")
  endif()
endforeach()

foreach(rooc_module IN LISTS rooc_modules)
  get_filename_component(rooc_directory "${rooc_module}" DIRECTORY)
  file(RELATIVE_PATH rooc_relative_lib "${rooc_directory}" "${rooc_root}/lib")
  execute_process(
    COMMAND "${rooc_patchelf}" --set-rpath "$ORIGIN/${rooc_relative_lib}"
            "${rooc_module}"
    RESULT_VARIABLE rooc_result ERROR_VARIABLE rooc_error)
  if(NOT rooc_result EQUAL 0)
    message(FATAL_ERROR "Could not set runtime path for ${rooc_module}: ${rooc_error}")
  endif()
endforeach()
)cmake";

    std::filesystem::create_directories(build_dir);
    const auto path = build_dir / "linux_distribution.cmake";
    std::ofstream file(path);
    if (!file)
    {
      throw Roo::RooException("Could not write Linux distribution script: " + path.string());
    }
    file << script.str();
    if (!file)
    {
      throw Roo::RooException("Could not finish Linux distribution script: " +
                              path.string());
    }
  }
} // namespace Rooc
