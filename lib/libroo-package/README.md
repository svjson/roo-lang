# roo-package

`roo-package` is the package loading layer that sits next to `libroo`.
It reads `package.edn`, resolves local package dependencies, builds Roo load
paths, loads native libraries declared by a package, and loads package bootstrap
namespaces.

This library is deliberately outside `libroo`. `libroo` stays an
embeddable language runtime; embedders that want package loading can opt into
this layer and wire it into their runtime.

This document describes how the package layer works so far. The shape is usable,
but it is not a final package manager or distribution format yet.

## Package Manifest

A package is a directory containing `package.edn`:

```lisp
{:name example-app
 :version "0.1.0"
 :description "Example package."
 :dependencies {utility "file:../utility"
                example-runner "file:../example-runner"}
 :dev {:dependencies {proof "0.1.0"}
       :namespace-roots {example-app "test"}}
 :runtimes {:roo ">=0.1.0-alpha.1 <0.2.0"}
 :load-roots ["src"]
 :autoloads [example.bootstrap]
 :config {example-runner {:mode :fast}}
 :tools {run example.tools/run}
 :entry-points [example.app]
 :run example-runner}
```

Current fields:

- `:name` is the package name.
- `:version` is the package version string.
- `:description` is optional descriptive text.
- `:dependencies` maps dependency names to local package locations or metadata.
- `:dev` contains development-only `:dependencies`, `:load-roots`, and
  `:namespace-roots`. Other entries are left available for tools that consume
  the manifest directly.
- `:runtimes` maps runtime names to supported semantic version constraints.
- `:load-roots` lists package-relative Roo source roots.
- `:namespace-roots` maps namespace prefixes to one package-relative source
  root or a vector of package-relative source roots.
- `:native-libraries` lists package-relative or absolute native libraries.
- `:autoloads` lists namespaces loaded after native libraries are available.
- `:config` maps package names to package-specific configuration data.
- `:tools` maps tool names to qualified functions exposed by this package.
- `:entry-points` lists namespaces loaded when running the package directory.
- `:main` names a qualified function to invoke as the package application entry.
- `:run` names a dependency package whose `run` tool should be used as the
  package application runner.

## Pure Roo Dependencies

Dependencies can be resolved from local paths or from the local Roo package
repository.

The shortest form uses a `file:` string:

```lisp
{:dependencies {utility "file:../utility"}}
```

The expanded local path form can include a version:

```lisp
{:dependencies {utility {:version "0.1.0"
                         :path "../utility"}}}
```

If both `:version` and `:path` are specified, the dependency manifest at that
path must have the requested version.

Dependency paths are resolved relative to the package that declares them. The
load plan is dependency-first, so dependency source roots are added before the
depending package's own effective load roots.

Version-only dependencies are resolved from package search roots:

```lisp
{:dependencies {utility "0.1.0"}}
```

The local repository search root defaults to:

```text
~/.local/share/roo/pkg
```

The expected repository layout is:

```text
~/.local/share/roo/pkg/
  utility/
    0.1.0/
      package.edn
      src/
```

For compatibility with source-tree development, the resolver also keeps looking
for sibling package roots such as `../utility/package.edn`.

## Namespace Roots

By default, Roo file namespace loading maps dots to directories:

```text
mylib.stuff.core -> mylib/stuff/core.roo
```

That works, but it can force package directory layouts to repeat namespace
prefixes. A package can declare namespace roots when a namespace prefix should
start at a specific directory:

```lisp
{:name mylib
 :version "0.1.0"
 :load-roots ["src"]
 :namespace-roots {mylib.stuff "src/roo/main-stuff"}}
```

With that manifest, loading `mylib.stuff.core` first tries:

```text
src/roo/main-stuff/core.roo
```

before falling back to relative namespace inference and then the default
full-path lookup.

Namespace roots are prefix mappings. The longest matching prefix wins, so a
more specific mapping such as `mylib.stuff.ui` takes precedence over `mylib`.
If a prefix can be loaded from more than one source root, use a vector. Paths
are tried in the order declared:

```lisp
{:name mylib
 :version "0.1.0"
 :load-roots ["src" "test"]
 :namespace-roots {mylib.stuff ["src/roo/main-stuff"
                                "test/roo/main-stuff"]}}
```

Namespace-root paths are also effective load roots. A manifest can omit
`:load-roots` when its namespace roots describe every source directory it
exposes. When an explicit load root already equals or contains a namespace-root
path, Roo does not add a redundant path.

## Development Overlay

Development dependencies and sources can be declared without making them part
of the installed or normally executed package:

```lisp
{:name example-app
 :version "0.1.0"
 :namespace-roots {example-app "src"}
 :dev {:dependencies {proof "0.1.0"}
       :namespace-roots {example-app "test"}}}
```

Only the root package's `:dev` map is selected, and only when a bare tool such
as `roo proof` names a direct development dependency. Dependencies retain their
production manifests. Development source and namespace roots precede the root
package's production roots, allowing development sources to shadow production
sources intentionally. Ordinary file and package execution use the production
plan and ignore `:dev`.

## Native Libraries

A package can declare native libraries in `:native-libraries`:

```lisp
{:name example
 :version "0.1.0"
 :load-roots ["src"]
 :native-libraries [{:name "example-native"
                     :version "0.1.0"
                     :path "native"
                     :namespaces [example.runtime]}]}
```

Fields:

- `:name` is the native package name reported by the library ABI.
- `:version` is the native package version reported by the library ABI.
- `:path` is either a library file path or a directory containing the library.
- `:namespaces` documents the namespaces the library is expected to provide.

When `:path` is a directory, the loader looks for the platform library filename
for `:name` in that directory:

- Linux: `lib{name}.so`
- macOS: `lib{name}.dylib`
- Windows: `{name}.dll`

For example, `{:name "example-native" :path "native"}` resolves to
`native/libexample-native.so` on Linux.

## Autoloads

Some packages need pure Roo namespaces to be loaded eagerly because those
namespaces define globals, register values, or bridge native namespaces into a
package-level API. Use `:autoloads` for that:

```lisp
{:name example
 :version "0.1.0"
 :load-roots ["src"]
 :native-libraries [{:name "example-native"
                     :path "native"
                     :namespaces [example.runtime]}]
 :autoloads [example.bootstrap]}
```

Autoload namespaces are loaded after native libraries are registered with the
runtime and before package entry points are loaded. That means an autoload
namespace may require namespaces provided by a native library.

## Package Layout

A package that combines Roo source and a native library can use this layout:

```text
example/
  package.edn
  README.md
  src/
    example/
      app.roo
  native/
    CMakeLists.txt
    include/
      example/
        native.h
    src/
      native.cpp
```

The manifest points Roo at `src` and points native loading at `native`:

```lisp
{:name example
 :version "0.1.0"
 :description "Example package."
 :dependencies []
 :load-roots ["src"]
 :namespace-roots {example "src/example"}
 :native-libraries [{:name "example-native"
                     :version "0.1.0"
                     :path "native"
                     :namespaces [example.runtime]}]
 :entry-points [example.app]}
```

The native library name and version in `package.edn` must match the values
returned by the native ABI.

## Native ABI

A native library must export this C symbol:

```c++
extern "C" ROO_NATIVE_EXPORT const RooNativePackageV1*
roo_native_package_v1();
```

The returned `RooNativePackageV1` describes the library:

```c++
static const RooNativePackageV1 package{
  ROO_NATIVE_ABI_VERSION,
  sizeof(RooNativePackageV1),
  "example-native",
  "0.1.0",
  ROO_NATIVE_CXX_ABI,
  load_native_package,
  last_error,
};
```

The loader checks:

- ABI version
- struct size
- package name
- package version
- Roo ABI token

The `load` callback receives a `RooNativeHostV1`. Register namespaces through
the host:

```c++
int load_native_package(const RooNativeHostV1* host)
{
  auto ns = std::make_unique<Roo::Namespace>("example.runtime");
  ns->set_origin(Roo::Namespace::Origin::native());
  ns->store("answer", AnswerFunction::make());
  return host->register_namespace(host->user, ns.release());
}
```

After `register_namespace` succeeds, ownership of the namespace has moved to the
host. Roo publishes all namespaces to the runtime only after every native load
entry point succeeds.

The V1 ABI has no unload callback. Validated V1 libraries remain mapped until
process exit.

## Building a Native Library

Build the native component as a shared library. The shared library must link
against `libroo` and `roo-package`, because it uses Roo runtime types
and the native package ABI.

A minimal CMake target looks like this:

```cmake
add_library(example_native SHARED
  src/native.cpp
)

set_target_properties(example_native PROPERTIES
  OUTPUT_NAME example-native
)

target_include_directories(example_native
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(example_native
  PUBLIC
    Roo::roo_shared
    Roo::package_shared
)
```

If the manifest uses `:path "native"`, stage the package into a build or
install tree and place the built artifact in that staged `native` directory:

```cmake
set(EXAMPLE_PACKAGE_STAGE_DIR
  "${CMAKE_BINARY_DIR}/package-stage/pkg/example"
)

add_custom_target(stage_example_package
  COMMAND ${CMAKE_COMMAND} -E make_directory
          ${EXAMPLE_PACKAGE_STAGE_DIR}/native
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_CURRENT_SOURCE_DIR}/../src
          ${EXAMPLE_PACKAGE_STAGE_DIR}/src
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          ${CMAKE_CURRENT_SOURCE_DIR}/../package.edn
          ${EXAMPLE_PACKAGE_STAGE_DIR}/package.edn
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          $<TARGET_FILE:example_native>
          ${EXAMPLE_PACKAGE_STAGE_DIR}/native/$<TARGET_FILE_NAME:example_native>
  DEPENDS example_native
)
```

That staging step is not magic or required by the loader. It is just one simple
way to make the built library land where `package.edn` says it will be without
writing generated binaries back into the source package.

## Loading From an Embedded Application

Applications that embed Roo can use `roo-package` to own a package-configured
runtime directly.

Link the host application against both libraries:

```cmake
find_package(roo-package REQUIRED)

target_link_libraries(my_app
  PRIVATE
    Roo::roo_shared
    Roo::package_shared
)
```

Use the package headers alongside the normal Roo runtime headers:

```c++
#include <roo/io/dir_root_file_system.h>
#include <roo-package/manifest.h>
#include <roo-package/runtime_environment.h>
```

The standard sequence is:

1. Create a filesystem that can read package manifests.
2. Resolve a load plan from the root package directory.
3. Construct an `ApplicationRuntime` from a replayable specification.
4. Register the specification as a worker environment when the application uses
   workers.
5. Read a file or load the package entry point namespaces.

Minimal example:

```c++
Roo::DirRootFileSystem manifest_fs("/");
auto plan = Roo::Package::resolve_load_plan(manifest_fs, "/path/to/package");
auto spec = Roo::Package::make_directory_application_runtime_spec(
  plan, {"/host/app/roo"});
Roo::Package::ApplicationRuntime application(spec);
Roo::Runtime& runtime = application.runtime();
runtime.read_file("example/app.roo");
```

Keep runtime-bound values and exceptions within the `ApplicationRuntime`
lifetime. Native V1 code remains mapped after this owner is destroyed, but
pointers into the destroyed runtime do not become valid detached values.

If the application already has its own load paths, use `merge_load_paths` or
`make_load_path_file_system(plan, extra_load_paths)`. Extra load paths come
first, then package source roots are appended in dependency-first order.

If the application has its own filesystem abstraction, populate
`ApplicationRuntimeSpec::make_inputs` with a factory that returns its owned file
system, namespace source, and any supporting filesystems. Advanced hosts that
must populate an existing `Runtime` can still call `load_native_libraries`
directly. Its `LoadedNativePackages` result records the activation but does not
control V1 library residency.

To run package entry point namespaces, load each namespace listed in
`plan.entry_points` through an `ns` form:

```c++
for (const auto& entry_point : plan.entry_points)
{
  runtime.eval("(ns host.package-entry (:require " + entry_point + "))",
               "<package-entry>");
}
```

Package tools are ordinary qualified functions declared by a package:

```lisp
{:name proof
 :tools {run proof.runner/run}}
```

An application can provide package-specific configuration with `:config`:

```lisp
{:name app
 :dependencies {proof "file:../proof"}
 :config {proof {:test-roots ["test" "integration"]}}}
```

An application can also declare that a dependency package's `run` tool is its
own application runner:

```lisp
{:name app
 :dependencies {proof "file:../proof"}
 :run proof}
```

The `roo` binary uses this to run dependency-provided tools. `roo proof`
from inside the application package loads the normal package environment, finds
the `proof` dependency, then invokes its `run` tool with a context map containing
the application package root, package name, load paths, tool name, and the
`proof` config block. Arguments after the tool name are forwarded in the context
as `:args`. When a package tool returns a number, `roo` truncates it toward zero
and uses the resulting integer as the process exit status when it is from 0
through 255. Nonfinite numbers, truncated results outside that range, and
nonnumeric return values all use the success default of exit status 0.

## Loading From the `roo` Binary

The `roo` binary uses this layer for package directories.

Running a package directory:

```sh
roo .
```

finds `package.edn`, resolves dependencies, merges package load roots into the
runtime load path, loads declared native libraries, loads `:autoloads`, and
requires the namespaces listed in `:entry-points`.

Running a file inside a package:

```sh
roo test/example/app_test.roo
```

uses the nearest parent `package.edn` to resolve the same package load paths and
native libraries, then loads `:autoloads` before reading the file.

Running a dependency-provided package tool:

```sh
roo proof --reporter tree --filter '*checkout*'
```

uses the nearest parent `package.edn`, selects the development plan when the
tool is a direct `:dev :dependencies` entry and otherwise selects the production
plan, then invokes the dependency package's declared `run` tool with package
context data and forwarded tool arguments.

## Current Limitations

- This is not a package manager. There is no registry, download step, lockfile,
  install cache, publishing workflow, or semver resolver.
- Dependencies can be local paths or versioned packages in the local repository.
- The `package.edn` shape is still expected to change.
- Native ABI versioning is minimal and currently C++-oriented.
- Native libraries must be built separately and placed where `:path` points.
- There is no automatic build step for native libraries.
- `:namespaces` is metadata for the manifest/load plan; it does not create
  namespaces by itself. The native library must register them when loaded.
- There is no mixed namespace merge story yet. A namespace is currently provided
  by Roo source or by a native library.
- Validated V1 native libraries remain mapped until process exit. Package
  deactivation and physical unloading are not currently supported.
- Package tool dispatch currently runs the dependency package's `run` tool only.

## Existing Examples

- `pkg/proof` is the main package with Roo source and a native library.
- `lib/libroo-package/test/tests/native_test_package.cpp` is a minimal native
  library used by package loader tests.
- `lib/libroo-package/test/tests/manifest_test.cpp` contains focused examples
  for manifest parsing, dependency resolution, load path creation, and native
  library loading.
