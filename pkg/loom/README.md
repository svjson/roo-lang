# Loom

Loom is a Roo package manager.

It manages packages in a shared local repository instead of creating project-local dependency trees. A project can depend on a package by name and version, and Roo tooling can resolve that package from the local repository.

Remote repositories are not implemented yet. For now, Loom installs packages from local source directories.

## Local Repository

The default repository is:

```text
~/.local/share/roo/pkg
```

Packages are stored by name and version:

```text
~/.local/share/roo/pkg/<name>/<version>
```

For example:

```text
~/.local/share/roo/pkg/proof/0.1.0/package.edn
```

Projects can then refer to installed packages by version:

```edn
{:dependencies {proof "0.1.0"}}
```

Use `-R <dir>` or `--package-repository <dir>` with any Loom command to operate
on a different package repository root.

## Running Loom From Source

From the repository root:

```sh
./build/roo pkg/loom <command>
```

Example:

```sh
./build/roo pkg/loom list
```

## Installing the Loom Binary

From the repository root:

```sh
make install-loom
```

This installs Loom's versioned package through Loom and installs the generated
command into `$(PREFIX)/bin` through the rooc-generated CMake install contract.

The default `PREFIX` is:

- `~/.local` when `~/.local/bin` is already on `PATH`
- `/usr/local` otherwise

After installation:

```sh
loom list
```

## Commands

### init

Create a package manifest:

```sh
loom init
```

By default, Loom writes `package.edn` in the current directory, uses the
directory name as the package name, sets the version to `0.1.0`, and includes
`src` as the load root:

```edn
{:name my-package
 :version "0.1.0"
 :dependencies []
 :load-roots ["src"]}
```

You can initialize a different directory and override the generated package
name or version:

```sh
loom init /path/to/package --name my-package --version 0.2.0
```

Loom refuses to overwrite an existing `package.edn`.

### install

Copy a local package into the repository:

```sh
loom install /path/to/package
```

This reads `/path/to/package/package.edn`, validates the manifest, and installs the package to:

```text
<repo>/<name>/<version>
```

If that package version already exists, Loom removes the old installed version first. This prevents stale files from surviving reinstalls.

Loom installs the manifest's effective production/non-dev/non-tool load roots. Paths declared 
by `:namespace-roots` are included when no equal or ancestor `:load-roots` entry already covers
them, so a namespace-root-only package is installable. The development overlay is not installed.

### link

Install a package as a symlink to its source directory:

```sh
loom link /path/to/package
```

This creates:

```text
<repo>/<name>/<version> -> /path/to/package
```

Linked packages are useful during local development. Other projects can depend on them by name and version without knowing where the source checkout lives:

```edn
{:dependencies {pixils "0.1.0"}}
```

`install --link` is equivalent:

```sh
loom install /path/to/package --link
```

### uninstall

Remove an installed package version:

```sh
loom uninstall proof@0.1.0
```

The two-argument form is also accepted:

```sh
loom uninstall proof 0.1.0
```

For linked packages, uninstall removes the symlink from the local repository. It does not remove the source package directory.

### list

List installed package versions:

```sh
loom list
```

Output:

```text
loom@0.1.0
proof@0.1.0
```

### info

Show manifest information for an installed package:

```sh
loom info proof@0.1.0
```

Output includes the installed path, description, load roots, dependencies, and native libraries.

### deps

Display the dependency graph for a package directory:

```sh
loom deps /path/to/package
```

Tree output uses the same line-drawing style as `tree`:

```text
app@0.1.0
├── pixils@0.1.0
│   └── proof@0.1.0
└── proof@0.1.0
```

Missing packages are marked:

```text
app@0.1.0
└── missing@1.0.0 (! missing)
```

Repeated dependency markers are opt-in:

```sh
loom deps /path/to/package --show-repeated
```

Flat output is also available:

```sh
loom deps /path/to/package --flat
```

Dependency scope defaults to the package's main dependencies. Select only the
root package's development dependencies, or both main and development
dependencies, with `--scope`:

```sh
loom deps /path/to/package --scope dev
loom deps /path/to/package --scope all
```

Scope applies only to the root package. Dependencies always contribute their
main transitive dependency closure. When `all` selects the same normalized
package name from both scopes, the development declaration wins.

## Package Manifests

Loom expects each package directory to contain `package.edn`.

Minimal example:

```edn
{:name my-package
 :version "0.1.0"
 :dependencies []
 :load-roots ["src"]}
```

`:load-roots` may be omitted when `:namespace-roots` describes every source
directory the package exposes:

```edn
{:name my-package
 :version "0.1.0"
 :dependencies []
 :namespace-roots {my-package "src"}}
```

Versioned dependencies resolve through the local repository:

```edn
{:dependencies {proof "0.1.0"}}
```

Local path dependencies are also understood by `loom deps`:

```edn
{:dependencies {proof "file:../proof"
                pixils {:path "../pixils"}}}
```

Path dependencies are resolved relative to the package that declares them.

## Current Limitations

- There is no remote registry or fetch command yet.
- There is no lockfile yet.
- `info` does not yet display whether an installed package is copied or linked.
- Version conflict reporting is still basic.

## Tests

From the repository root:

```sh
make test:loom-cli
```

This runs Loom's proof suite and CLI smoke tests.

## License

© 2026 Sven Johansson. [MIT Licensed](../../LICENSE)
