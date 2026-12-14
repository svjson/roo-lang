cmake_minimum_required(VERSION 3.20)
project(roo_android_sdk_smoke LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(roo REQUIRED CONFIG)
find_package(roo-package REQUIRED CONFIG)

foreach(target Roo::roo Roo::roo_static Roo::roo_shared Roo::package_static Roo::package_shared)
  if(NOT TARGET ${target})
    message(FATAL_ERROR "Android SDK is missing CMake target ${target}")
  endif()
endforeach()

add_library(roo_android_sdk_smoke SHARED smoke.cpp)
target_link_libraries(roo_android_sdk_smoke PRIVATE Roo::roo Roo::package_shared)
