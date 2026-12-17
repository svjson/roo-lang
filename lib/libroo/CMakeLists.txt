get_filename_component(ROO_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

set(roo_SOURCES
  src/roo/host/std_adapter.cpp
  src/roo/bind.cpp
  src/roo/context.cpp
  src/roo/io/dir_root_file_system.cpp
  src/roo/io/embedded_file_system.cpp
  src/roo/io/file_system.cpp
  src/roo/io/file_system_namespace_source.cpp
  src/roo/io/null_file_system.cpp
  src/roo/io/packaged_file_system.cpp
  src/roo/io/read_stream.cpp
  src/roo/namespace_loader.cpp
  src/roo/ordered_namespace_source.cpp
  src/roo/exec.cpp
  src/roo/runtime/comparison.cpp
  src/roo/runtime/dict.cpp
  src/roo/runtime/deep_copy.cpp
  src/roo/runtime/eval_plan.cpp
  src/roo/runtime/exec_node.cpp
  src/roo/runtime/file_walk.cpp
  src/roo/runtime/node.cpp
  src/roo/runtime/lower.cpp
  src/roo/runtime/number.cpp
  src/roo/runtime/pool.cpp
  src/roo/runtime/pretty_print.cpp
  src/roo/runtime/seq.cpp
  src/roo/runtime/str.cpp
  src/roo/runtime/time.cpp
  src/roo/runtime/walk.cpp
  src/roo/runtime/worker.cpp
  src/roo/runtime/value.cpp
  src/roo/form.cpp
  src/roo/host/object.cpp
  src/roo/host/schema.cpp
  src/roo/host/transform.cpp
  src/roo/host/type.cpp
  src/roo/impl.cpp
  src/roo/lang.cpp
  src/roo/lang/ast/ast_namespace.cpp
  src/roo/lang/ast/reader.cpp
  src/roo/lang/base.cpp
  src/roo/lang/bind_form.cpp
  src/roo/lang/branch.cpp
  src/roo/lang/err.cpp
  src/roo/lang/func.cpp
  src/roo/lang/io/file.cpp
  src/roo/lang/io/fs.cpp
  src/roo/lang/io/io_namespace.cpp
  src/roo/lang/io/path.cpp
  src/roo/lang/io/stream.cpp
  src/roo/lang/loop.cpp
  src/roo/lang/math.cpp
  src/roo/lang/math/angle.cpp
  src/roo/lang/math/math_namespace.cpp
  src/roo/lang/math/trig.cpp
  src/roo/lang/num.cpp
  src/roo/lang/operator.cpp
  src/roo/lang/predicate.cpp
  src/roo/lang/rewrite.cpp
  src/roo/lang/seq.cpp
  src/roo/lang/seq_func.cpp
  src/roo/lang/string.cpp
  src/roo/lang/string/predicate.cpp
  src/roo/lang/string/replace.cpp
  src/roo/lang/string/string_namespace.cpp
  src/roo/lang/struct.cpp
  src/roo/lang/time.cpp
  src/roo/lang/tty/tty.cpp
  src/roo/lang/tty/tty_namespace.cpp
  src/roo/lang/worker/worker.cpp
  src/roo/lang/worker/worker_namespace.cpp
  src/roo/lexer.cpp
  src/roo/exception.cpp
  src/roo/namespace.cpp
  src/roo/parser.cpp
  src/roo/reader.cpp
  src/roo/runtime.cpp
  src/roo/scope.cpp
  src/roo/struct.cpp
  src/roo/type.cpp
)

add_library(roo_objects OBJECT ${roo_SOURCES})
add_library(roo_benchmark_objects OBJECT
  ${roo_SOURCES}
  src/roo/benchmark/counters.cpp
)

foreach(target roo_objects roo_benchmark_objects)
  target_include_directories(${target}
    PRIVATE
      ${ROO_ROOT_DIR}/lib/libroo/include
  )
  target_compile_definitions(${target}
    PRIVATE
      ROO_BUILDING_ROO
  )
  set_target_properties(${target} PROPERTIES POSITION_INDEPENDENT_CODE ON)
endforeach()

target_compile_definitions(roo_benchmark_objects
  PRIVATE
    ROO_ENABLE_BENCHMARK_COUNTERS
)
set_target_properties(roo_benchmark_objects PROPERTIES EXCLUDE_FROM_ALL ON)

add_library(roo INTERFACE)
add_library(roo_static STATIC $<TARGET_OBJECTS:roo_objects>)
add_library(roo_shared SHARED $<TARGET_OBJECTS:roo_objects>)

add_library(Roo::roo ALIAS roo)
add_library(Roo::roo_static ALIAS roo_static)
add_library(Roo::roo_shared ALIAS roo_shared)

set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)

target_link_libraries(roo_objects PRIVATE Threads::Threads)
target_link_libraries(roo_benchmark_objects PRIVATE Threads::Threads)

foreach(target roo_static roo_shared)
  set_target_properties(${target} PROPERTIES
    OUTPUT_NAME roo
  )

  target_link_libraries(${target} PUBLIC Threads::Threads)

  target_include_directories(${target}
    PUBLIC
      $<BUILD_INTERFACE:${ROO_ROOT_DIR}/lib/libroo/include>
      $<INSTALL_INTERFACE:include>
  )
endforeach()

target_compile_definitions(roo_static
  INTERFACE
    ROO_STATIC_DEFINE
)

set_target_properties(roo_shared PROPERTIES
  VERSION ${PROJECT_VERSION}
  SOVERSION ${ROO_ABI_VERSION}
)

if(WIN32)
  set_target_properties(roo_static PROPERTIES
    ARCHIVE_OUTPUT_NAME roo-static
  )
  set_target_properties(roo_shared PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
  )
endif()

target_link_libraries(roo INTERFACE roo_shared)

if(ROO_BUILD_TESTS)
  add_subdirectory(test)
endif()
