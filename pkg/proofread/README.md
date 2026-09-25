# proofread

`proofread` provides static analysis and automatic fixes for Roo source.

## Checking Files

Check one or more files:

```sh
proofread src/app.roo src/other.roo
```

The explicit `check` command is equivalent:

```sh
proofread check src/app.roo src/other.roo
```

Check files matched by a shell-style pattern:

```sh
proofread 'src/*.roo'
```

Quote patterns when you want `proofread` to expand them instead of your shell.

Check a directory recursively:

```sh
proofread src
```

At Roo package roots, directory discovery honors the package's configured load
roots. Hidden, `build`, `build-*`, and `dist` directories are skipped.

## Standard Input

Read one source document from standard input while retaining its path as the
diagnostic and configuration identity:

```sh
proofread --stdin-filename /absolute/path/to/src/app.roo < src/app.roo
```

The logical path does not need to exist. Proofread uses it for source
locations, file and extension rules, package metadata, and `.proofread.edn`
discovery, while always checking the document supplied on standard input.
`--stdin-filename` cannot be combined with positional files, directories, or
patterns.

## Diagnostics and Exit Status

The default reporter prints diagnostics as each file is checked:

```text
src/app.roo:12:3: warning redundant-do: Redundant do form
```

Each diagnostic contains its source location, severity, rule name, and message.
Use `--show-ranges` to include the complete source range when one is available.

The run ends with a summary:

```text
----------------------------------------
proofread: 2 files, 1 warning, 0 errors
----------------------------------------
```

Warnings do not make the command fail. Diagnostics configured as errors, parse
errors, read failures, and input-discovery failures produce a nonzero exit
status. Invalid command-line arguments use exit status `2`.

The only selectable reporter is currently `simple`:

```sh
proofread --reporter simple src
```

Group diagnostics with `--group-by`. Criteria are applied in order, so
`rule,namespace` groups first by rule and then by namespace:

```sh
proofread --group-by rule,namespace src
```

Supported grouping criteria are `rule`, `namespace`, `file`, and `package`.
The option is repeatable, so the following creates the same kind of cascade:

```sh
proofread --group-by package --group-by rule src
```

## Fixing Diagnostics

Apply every eligible mechanical replacement with the `fixup` command:

```sh
proofread fixup src
```

Proofread fixes one file at a time, rechecking it until no further eligible
replacement remains. A replacement that produces invalid source is not
retained. Diagnostics that disappear are reported as `RESOLVED`; diagnostics
that remain are reported as `UNRESOLVED`.

```text
RESOLVED   - src/app.roo:11:3: warning use-head: Use head
UNRESOLVED - src/app.roo:27:3: warning redundant-function: Inline redundant function
-------------------------------------------------
proofread: 1 file, 1 fixed, 1 warning, 0 errors
-------------------------------------------------
```

The fixed count includes diagnostics that disappear as a consequence of
another replacement. Remaining warnings do not make fixup fail; remaining
error diagnostics do.

Restrict fixup to selected rules with repeatable `-i` or `--include-rule`
options. Rule names may also be comma-separated:

```sh
proofread fixup -i use-head,use-thread-first src
proofread fixup -i use-head -i use-thread-first src
```

Remove selected rules from the fixup set with repeatable `-e` or
`--exclude-rule` options:

```sh
proofread fixup -e docstring-indentation src
```

When include and exclude filters name the same rule, exclusion wins. The rule
is still checked and reported; these options only control which replacements
fixup may apply. Unknown rule names are rejected.

Fixup selection is not currently read from `.proofread.edn`; use the
command-line filters for each fixup run.

Fix standard input without mixing reporter output into the transformed source:

```sh
proofread fixup --stdin-filename /absolute/path/to/src/app.roo \
  < src/app.roo > fixed.roo
```

In this mode, transformed source is written to standard output. Diagnostics,
fixup warnings, and the summary are written to standard error.

## Querying Suggestions

Use `suggest` to retrieve structured suggestions that contain a one-based
source position:

```sh
proofread suggest src/app.roo --line 12 --column 5
```

The command prints matching diagnostics, ordered from the innermost source
range to the outermost. Diagnostics without a mechanical suggestion are not
included.

## Rules

Rules are enabled as warnings by default.

### Direct Conditions

| Rule                     | Description                                                                                                                                               |
|--------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------|
| `redundant-self-binding` | Reports `if-let` and `when-let` forms that bind a symbol to itself.                                                                                       |
| `use-if-let`             | Reports `let` plus `if` forms that can be written as `if-let`.                                                                                            |
| `use-when-let`           | Reports `let` plus `when` forms, repeated keyword lookup conditions, and `if-let` forms with no meaningful else branch that can be written as `when-let`. |
| `use-case`               | Reports `if` chains and `cond` forms that dispatch on equality against literals for the same expression and can be written as `case`.                     |
| `use-cond-thread-first`  | Reports conditional struct transformations and conditional map merges that can be written with `cond->`.                                                  |
| `flatten-if-pyramid`     | Reports nested `if` forms with repeated branches that can be combined into a flatter condition.                                                           |
| `use-cond`               | Reports nested predicate `if` chains that can be written as `cond`.                                                                                       |
| `use-when`               | Reports `if` forms with no meaningful else branch.                                                                                                        |
| `use-unless`             | Reports `if` forms with an empty then branch.                                                                                                             |

### Higher-Order Sequences

| Rule             | Description                                                                                                                   |
|------------------|-------------------------------------------------------------------------------------------------------------------------------|
| `use-flat-map`   | Reports `(flatten (map seq f))` forms that can be written as `flat-map`.                                                      |
| `use-find-first` | Reports `head` calls over `filter` results that can be written as `find-first`.                                               |
| `use-keep`       | Reports mapped conditional results, mapped filtered sequences, and filtered mapped nil results that can be written as `keep`. |

### Loops

| Rule              | Description                                                                                         |
|-------------------|-----------------------------------------------------------------------------------------------------|
| `use-for-indexed` | Reports `while` loops that manually index through a collection and can be written as `for-indexed`. |
| `use-reduce`      | Reports collection loops that mutate surrounding loop-carried state and can be written as `reduce`. |

### Simple Expressions

| Rule                         | Description                                                                                                                                                                       |
|------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `use-head`                   | Reports `(nth value 0)` forms that can be written as `head`.                                                                                                                      |
| `use-slice`                  | Reports nested `tail` calls that can be written as one `slice`.                                                                                                                   |
| `flatten-struct-operations`  | Reports nested `assoc`, `assoc-in`, `dissoc`, `dissoc-in`, `update`, and `update-in` calls that can be written as one variadic call.                                              |
| `use-thread-first`           | Reports mixed nested `assoc`, `assoc-in`, `dissoc`, `dissoc-in`, `update`, and `update-in` transformations that can be written as one `->` form.                                  |
| `use-clamp`                  | Reports nested `min` and `max` calls that can be written as `clamp`.                                                                                                              |
| `use-for`                    | Reports `map` calls with inline functions that can be written as `for`.                                                                                                           |
| `use-empty?`                 | Reports count comparisons to zero that can be written as `empty?`.                                                                                                                |
| `use-not-empty?`             | Reports positive count checks and negated `empty?` calls that can be written as `not-empty?`.                                                                                     |
| `use-not=`                   | Reports negated equality checks that can be written as `not=`.                                                                                                                    |
| `use-nil?`                   | Reports equality checks against `nil` that can be written as `nil?`.                                                                                                              |
| `use-contains?`              | Reports `index-of` presence checks and `any?` equality membership scans that can be written as `contains?`.                                                                       |
| `use-any?`                   | Reports `find-index` and `find-first` calls used only as presence checks that can be written as `any?`.                                                                           |
| `use-some?`                  | Reports negated `nil?` checks that can be written as `some?`.                                                                                                                     |
| `use-string-starts-with?`    | Reports leading-character substring checks and branches that can use `string/starts-with?`.                                                                                       |
| `use-string?`                | Reports `some?` checks that guard string operations and can be written as `string?`.                                                                                              |
| `use-type-predicate`         | Reports `type-of` equality checks that have a direct type predicate.                                                                                                              |
| `use-update`                 | Reports `assoc` forms that derive a key's new value from its current value and can be written as `update`.                                                                        |
| `redundant-some?`            | Reports redundant `some?` checks around non-predicate symbols and keyword lookups in predicate positions.                                                                         |
| `use-argument-destructuring` | Reports function-body `let` bindings that can move keyword lookups into argument destructuring.                                                                                   |
| `redundant-let`              | Reports single-binding `let` forms whose simple value is used once and can be inlined.                                                                                            |
| `redundant-let-binding`      | Reports simple bindings used once within larger `let` forms that can be inlined.                                                                                                  |
| `redundant-let-rebind`       | Reports adjacent self-rebinding `cond->` transformations that can be combined.                                                                                                    |
| `redundant-empty-default`    | Reports empty collection defaults whose consumers already treat `nil` as an empty collection.                                                                                     |
| `use-get-with-default`       | Reports `(or (get value key) default)` forms with simple fallbacks that can be written as `(get value key default)`. Computed fallbacks and lookup chains remain as `or`.         |
| `use-get-in-with-default`    | Reports `(or (get-in value path) default)` forms with simple fallbacks that can be written as `(get-in value path default)`. Computed fallbacks and lookup chains remain as `or`. |
| `use-keyword-lookup`         | Reports `(get value :key)` forms that can be written as `(:key value)`.                                                                                                           |
| `redundant-map-check`        | Reports redundant `map?` guards before keyword lookup.                                                                                                                            |
| `use-append`                 | Reports `(concat values [item])` forms that can be written as `(append values item)`.                                                                                             |
| `use-select-keys`            | Reports map literals that copy three or more matching keys from the same source map and can be written as `select-keys`.                                                          |

### Names

| Rule                  | Description                                                                           |
|-----------------------|---------------------------------------------------------------------------------------|
| `kebab-case-name`     | Reports symbol identifiers containing underscores.                                    |
| `kebab-case-filename` | Reports underscores in Roo source filenames, except for directory-entry source files. |

### Formatting

| Rule                    | Description                                                                                                         |
|-------------------------|---------------------------------------------------------------------------------------------------------------------|
| `docstring-indentation` | Reports nonblank docstring continuation lines that are not indented to at least one column after the opening quote. |

### Redundant Functions

| Rule                 | Description                                                                              |
|----------------------|------------------------------------------------------------------------------------------|
| `redundant-function` | Reports functions that only name a simple specialized call and are clearer when inlined. |

### Redundant `do` Forms

| Rule           | Description                                                                                                                                                |
|----------------|------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `redundant-do` | Reports unnecessary `do` forms, including single-expression wrappers and `do` forms that wrap a whole body where multiple expressions are already allowed. |

## Configuration

`proofread` automatically reads `.proofread.edn` files from parent directories
down to each checked file. Nested files overlay parent configuration; maps
merge recursively and other values replace their parent value.

Disable a rule with `:off` or `false`, or change its severity:

```edn
{:rules {:redundant-do :off
         :use-head {:severity :error}}}
```

Rules configured with `:severity :error` are counted as errors and make the run
fail if they remain unresolved.

Some rules accept options under their rule entry:

```edn
{:rules {:redundant-let
         {:options {:additional-simple-call-heads ["custom-simple"]}}
         :use-argument-destructuring
         {:options {:allow-renamed-keyword-lookups false}}}}
```

Supported rule options:

- `redundant-let` and `redundant-let-binding`:
  - `:additional-simple-call-heads` adds call names treated as simple.
  - `:simple-call-heads` replaces the default call names treated as simple.
- `redundant-function`:
  - `:ignore-function-names` replaces the function names exempt from the rule.
- `use-argument-destructuring`:
  - `:allow-renamed-keyword-lookups` controls whether a keyword lookup may be
    destructured under a different local name.

## Command Information

Show help or the installed version:

```sh
proofread --help
proofread --version
```

## Running From Source

From a Roo source checkout:

```sh
./build/roo pkg/proofread src/app.roo
```

## Current Limitations

- Recursive `**` glob behavior is not implemented. Pass a directory to check a
  tree recursively.

## License

© 2026 Sven Johansson. [MIT Licensed](../../LICENSE)
