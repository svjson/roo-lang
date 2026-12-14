include(${ROO_ROOT_DIR}/cmake/rooTestDeps.cmake)
include(${ROO_ROOT_DIR}/cmake/rooTestRuntime.cmake)
include(GoogleTest)

file(GLOB_RECURSE ROO_PACKAGE_TEST_SOURCES tests/*.cpp)
list(FILTER ROO_PACKAGE_TEST_SOURCES EXCLUDE REGEX "native_test_package\\.cpp$")

enable_testing()

add_library(roo-package-test-native SHARED
  tests/native_test_package.cpp
)

add_library(roo-package-test-incompatible-native SHARED
  tests/incompatible_native_test_package.cpp
)

target_link_libraries(roo-package-test-native
  PRIVATE
    Roo::roo_shared
)

target_include_directories(roo-package-test-native
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

target_include_directories(roo-package-test-incompatible-native
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

add_executable(testpackage ${ROO_PACKAGE_TEST_SOURCES})
add_dependencies(testpackage
  roo-package-test-native
  roo-package-test-incompatible-native
)

set_target_properties(testpackage PROPERTIES
  BUILD_RPATH "$<TARGET_FILE_DIR:roo_shared>;$<TARGET_FILE_DIR:roo-package_shared>;$<TARGET_FILE_DIR:roo-package-test-native>"
  BUILD_RPATH_USE_LINK_PATH OFF
)

target_link_libraries(testpackage
  GTest::gtest
  GTest::gtest_main
  GTest::gmock
  roo-package_shared
)

roo_copy_runtime_dlls(testpackage
  roo_shared
  roo-package_shared
  roo-package-test-native
  roo-package-test-incompatible-native
)

if(ANDROID)
  if(NOT ROO_ANDROID_TEST_DEVICE_DIR)
    message(FATAL_ERROR "ROO_ANDROID_TEST_DEVICE_DIR is required for Android package tests")
  endif()
  set(ROO_PACKAGE_TEST_DIR "${ROO_ANDROID_TEST_DEVICE_DIR}/package")
  set(ROO_PACKAGE_TEST_NATIVE_LIBRARY
    "${ROO_ANDROID_TEST_DEVICE_DIR}/$<TARGET_FILE_NAME:roo-package-test-native>")
  set(ROO_PACKAGE_TEST_INCOMPATIBLE_NATIVE_LIBRARY
    "${ROO_ANDROID_TEST_DEVICE_DIR}/$<TARGET_FILE_NAME:roo-package-test-incompatible-native>")
else()
  set(ROO_PACKAGE_TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
  set(ROO_PACKAGE_TEST_NATIVE_LIBRARY "$<TARGET_FILE:roo-package-test-native>")
  set(ROO_PACKAGE_TEST_INCOMPATIBLE_NATIVE_LIBRARY
    "$<TARGET_FILE:roo-package-test-incompatible-native>")
endif()

target_compile_definitions(testpackage
  PRIVATE
    ROO_PACKAGE_TEST_DIR="${ROO_PACKAGE_TEST_DIR}"
    ROO_PACKAGE_TEST_NATIVE_LIBRARY="${ROO_PACKAGE_TEST_NATIVE_LIBRARY}"
    ROO_PACKAGE_TEST_INCOMPATIBLE_NATIVE_LIBRARY="${ROO_PACKAGE_TEST_INCOMPATIBLE_NATIVE_LIBRARY}"
)

gtest_discover_tests(testpackage)
