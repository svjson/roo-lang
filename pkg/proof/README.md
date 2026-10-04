# proof

`proof` is the canonical test framework for Roo.

It is intentionally small: tests are ordinary Roo code, assertions are built
around a single primitive form, and scenario-style tests are just structured
blocks layered on top of normal execution.

## Basic Use

Require `proof.core` without an alias when writing tests:

```lisp
(ns sample.tests
  (:require proof.core))

(deftest addition
  (is (= 4 (+ 2 2))))

(run)
```

`run` executes the registered tests, prints a report, and returns the result
maps.

Example output:

```text
  PASS addition
----------------------------------------
proof: 1 passed, 0 failed, 1 total (1ms)
----------------------------------------
```

Use `run-selected` to run only registered tests matching a selection map:

```lisp
(run-selected {:filter "*checkout*"})
(run-selected {:namespace "app.checkout"})
(run-selected {:namespace "app"
               :include-sub-namespaces? true
               :filter "*discount*"})
```

Discovery and namespace loading still happen before selection. The `:filter`
option supports `*` as a wildcard and matches both bare test names and qualified
names such as `app.checkout-test/applies-discount`. The `:namespace` option
matches an exact namespace by default. Add `:include-sub-namespaces? true` to
also include namespaces below that prefix.

## Assertions

Use `is` for the canonical assertion form:

```lisp
(is (= 4 (+ 2 2)))
(is (> hp 0))
(is (nil? value))
```

`should` and `assert` are readability aliases for `is`:

```lisp
(should (= :ready state))
(assert (connected? socket))
```

`is`, `should`, and `assert` record a failure and stop the current test body.

Use `expect` when the test should continue after a failed check:

```lisp
(deftest receipt
  (expect (= 66 subtotal))
  (expect (= 5 discount))
  (expect (= 61 total)))
```

This is useful when one test should report several related failures in one run.

## Tests

Register tests with `deftest`:

```lisp
(deftest total-due-applies-discount
  (let [subtotal 66
        discount 5]
    (is (= 61 (- subtotal discount)))))
```

The test name is a symbol. The body is ordinary Roo code.

Use `clear!` if a test file or REPL session needs to reset the currently
registered tests and failures before defining new tests:

```lisp
(clear!)
```

## Scenarios

Syntactic support for the **given/when/then** idiom is provided by
`proof.scenario`. Require this namespace aliased to avoid colliding with the
`when` language form.

```roo
(ns sample.scenario-tests
  (:require proof.core
            [proof.scenario :as s]))

(deftest moving-onto-enemy-triggers-attack
  (s/given
    {:world (world/fixture :small-arena)
     :player (unit/fixture :player {:at [2 2]})
     :enemy (unit/fixture :enemy {:at [3 2]})})

  (s/when [{:keys [world player]}]
    (input/press world :right)
    (game/tick world 3)
    (events/drain world))

  (s/then [events {:keys [player]}]
    (is (= (unit/state player) :attacking))
    (is (= [:attack] (event/types events)))))
```

The phases execute in the order they occur and thread a current state through
the scenario:

- `given` takes no arguments and seeds the current state with its result.
- `when` receives the current state and replaces it with its result.
- `then` receives the current state but does not replace it. Consecutive `then`
  phases therefore observe the same state.
- After at least one `when`, `then` may receive the original `given` result as a
  second argument.

Both `when` and `then` may occur repeatedly. A later `when` continues from the
latest state even when one or more `then` phases appeared in between. A `then`
may also follow `given` directly:

```roo
(deftest advancing-a-world
  (s/given
    {:revision 1})

  (s/then [{:keys [revision]}]
    (is (= revision 1)))

  (s/when [{:keys [revision]}]
    {:revision (+ revision 1)})

  (s/then [{:keys [revision]}]
    (is (= revision 2)))

  (s/then [state]
    (is (valid? state)))

  (s/when [{:keys [revision]}]
    {:revision (+ revision 1)})

  (s/then [{:keys [revision]} original]
    (is (= revision 3))
    (is (= original {:revision 1}))))
```

The argument vectors use normal Roo function binding, including destructuring.
If a phase does not need a value, omit it from the argument vector:

```roo
(deftest simple-scenario
  (s/given
    4)

  (s/when [value]
    (+ value 1))

  (s/then [result]
    (is (= result 5))))
```

## Fixtures

Require `proof.fixture` without an alias and declare fixtures with
`(deffixture ...)`:

```roo
(ns sample.fixture-tests
  (:require proof.core
            proof.fixture))
```

Use `deffixture` to declare reusable fixture providers:

```roo
(deffixture commonborn-bootstrap
  {:storage :persistent
   :path "backend/commonborn-bootstrap.edn"
   :version 1
   :paths [[:known-people]
           [:boot-known-people]]}
  (expensive-bootstrap))

(deffixture hot-dog-salesman-fixture
  {}
  {:job :hot-dog-salesman})

(deffixture my-fixture
  {}
  {:fixture :my-fixture})
```

Fixture declaration options:

- `:kind`, either `:value` (the default) or `:scoped`.
- `:test`, optional `:before` and `:after` functions taking `[value config]`.
- `:fixture`, configuration defaults for dependencies, keyed by their aliases.
- `:storage`, either `:cache` or `:persistent`. The default is `:cache`.
- `:path`, the persistent fixture document path.
- `:version`, a persistent fixture version. Changing it regenerates the fixture.
- `:refresh?`, when true, always regenerates a persistent fixture.
- `:paths`, nested paths to retain from a generated value.

Storage and projection options apply only to `:value` fixtures. Existing
declarations keep their lazy, cached or persistent behavior.

A scoped fixture produces its value for each usage and can prepare and release
it around the test:

```roo
(deffixture account
  {:kind :scoped
   :test {:before (fn [account config] (start-account! account))
          :after (fn [account config] (stop-account! account))}}
  (fn [config] (make-account config)))

(deftest account/responds
  {:fixture {admin {:role :admin}}}
  [[admin account]]
  (is (= :ready (account-status admin))))
```

The scoped body runs once per usage. If it returns a function, Proof calls that
function with the local binding's configuration, or `nil`. Otherwise its result
is used directly. Both fixture hooks receive the same produced value and
configuration. Hook return values are ignored.

Fixture setup precedes the test's own setup; fixture cleanup follows the test's
own cleanup. Fixtures prepare in binding order, with dependencies prepared before
their consumers, and clean up in reverse preparation order. Preparation errors prevent the test from running and report
`ERROR`. Cleanup is still attempted for every produced fixture, including one
whose setup failed. Cleanup errors are reported without changing the primary
test outcome.

Value fixtures can also have test hooks. Those hooks receive a structural copy
of the cached or persistent data, so mutations to its nested collections stay
local to that test. Function references remain shared.

Test configuration keys name local fixture bindings. When a fixture is aliased,
that alias names its configuration and bound state throughout setup, the test
body, and cleanup. Different aliases create independent scoped instances.
Configuration expressions evaluate before preparation. The configuration is
passed to producers and hooks separately from declaration-option overrides.

### Fixture dependencies

A scoped fixture can declare dependencies in an inline producer function. Its
first parameter receives configuration; the remaining parameters name fixture
bindings, supplied after those fixtures have been prepared:

```roo
(deffixture seed
  {}
  (expensive-seed))

(deffixture state
  {:kind :scoped}
  (fn [config seed] (make-state seed config)))

(deffixture left
  {:kind :scoped
   :fixture {state {:initial 7}}}
  (fn [config state] {:state state}))

(deffixture right
  {:kind :scoped}
  (fn [config state] {:state state}))

(deffixture combined
  {:kind :scoped}
  (fn [config left right]
    {:left left
     :right right}))

(deftest combined/shares-state
  {:fixture {state {:initial 42}}}
  [combined state]
  (is (= state (:state (:left combined))))
  (is (= state (:state (:right combined)))))
```

Here, `state` identifies one instance throughout the test's fixture graph. Both
branches and the direct test binding receive that same instance. Repeated
producer parameters also receive that instance in each argument position, with
one preparation and cleanup for the alias. The next test
gets fresh scoped instances while `seed` retains its normal cache behavior.
Cleanup releases `combined`, `right`, `left`, and then `state`.

Dependency bindings support the same `provider`, `[alias provider]`, and
`[alias provider opts]` forms as test bindings, with symbol aliases. For example,
`(fn [config [source tmp-dir] [destination tmp-dir]] ...)` acquires two directories.
The test can configure `source` and `destination` even when it only binds their
consumer. Dependency aliases are shared across the entire test fixture graph;
different providers cannot claim the same alias.

Test `:fixture` entries override fixture-declared defaults by alias, replacing
the complete configuration for that alias. Conflicting defaults require an
explicit test override. Cycles, unknown providers, and conflicting alias
declarations report `ERROR` before fixture preparation starts.

Dependency consumers currently require `:kind :scoped`. Cached and persistent
value fixtures can supply dependencies without acquiring dependencies of their
own. Dependency declarations come from the final inline `fn` form of a scoped
fixture body. Existing literal bodies and computed configuration-only functions
retain their behavior. Hooks continue to receive only `[value config]`.
Per-binding overrides, including kind overrides, must preserve the dependency
requests and defaults used to plan the scope. Value fixtures do not interpret
scoped dependency declarations or their defaults.

### `tmp-dir`

The built-in `tmp-dir` scoped fixture creates one directory for each usage and
removes it, including its contents, after the test finishes:

```roo
(deftest storage/writes-a-file
  [tmp-dir]
  (io/spit! (io/join-path tmp-dir "result.txt") "result")
  (is (= "result" (io/slurp! (io/join-path tmp-dir "result.txt")))))

(deftest storage/uses-a-configured-directory
  {:fixture {tmp-dir "proof-storage-test"}}
  [tmp-dir]
  (is (io/directory? tmp-dir)))
```

These examples also require `[roo.io :as io]`. Without configuration, Proof
chooses a fresh name beneath the host temporary directory. A configured relative
path resolves beneath that directory; an absolute path selects its own location.
The bound value is the created directory's canonical absolute path. Parents must
already exist, and any existing entry at the requested path causes a fixture
preparation error. Cleanup runs after the test's own cleanup, including when the
test fails. Roots, traversal components, and other unsafe targets are rejected.

To use two temporary directories, bind and configure them under separate names:

```roo
(deftest storage/copies-a-file
  {:fixture {source "proof-copy-source"
             destination "proof-copy-destination"}}
  [[source tmp-dir]
   [destination tmp-dir]]
  (io/spit! (io/join-path source "data") "contents")
  (io/copy-file! (io/join-path source "data")
                 (io/join-path destination "data"))
  (is (= "contents" (io/slurp! (io/join-path destination "data")))))
```

`source` and `destination` each own a directory and its cleanup. Either alias
can omit configuration to receive an automatically named directory. A `tmp-dir`
configuration key is invalid here because the test has no binding with that
name.

Declared fixtures can be bound explicitly with `using-fixtures`:

```roo
(using-fixtures [[bootstrap commonborn-bootstrap]
                 [character hot-dog-salesman-fixture]]
  (is (= (:known-people bootstrap)
         (:boot-known-people bootstrap)))
  (is (= :hot-dog-salesman (:job character))))
```

`deftest` also accepts an optional fixture vector:

```roo
(deftest carries-family-through-social-memory
  [[bootstrap commonborn-bootstrap]
   my-fixture
   [character hot-dog-salesman-fixture]]
  (is (= (:known-people bootstrap)
         (:boot-known-people bootstrap)))
  (is (= :hot-dog-salesman (:job character))))
```

Each fixture spec may be:

```roo
fixture-name
[binding fixture-name]
[binding fixture-name opts]
```

Bare `fixture-name` is shorthand for `[fixture-name fixture-name]`. Use the
vector form when the fixture has a complex name or when the local binding should
use a shorter alias.

Anonymous fixture forms are also available when a fixture is only used locally:

```roo
(using-cache-fixture [data "bootstrap/commonborn"
                      (fn [] (expensive-bootstrap))]
  body...)

(using-persistent-fixture [world-map "world/default-map.edn"
                           (fn [] (generate-world-map))
                           {:version 1
                            :refresh? false
                            :paths [[:landmarks]
                                    [:paths]]}]
  body...)
```

Persistent fixtures are stored under `test/fixtures` by default. A package may
configure another root:

```edn
{:config {proof {:fixture-root "test/fixtures"}}}
```

The same setting can be supplied on the command line:

```text
roo proof --fixture-root test/fixtures
```

## Results

`run` returns a vector of result maps:

```lisp
[{:name addition :status :pass :elapsed-ms 0}
 {:name bad-math
  :status :fail
  :elapsed-ms 1
  :message "Expected 5, got 4."
  :failures [{:message "Expected 5, got 4."}]}]
```

Every result has:

- `:name`
- `:status`
- `:elapsed-ms`, the test body execution time in milliseconds

A passing result has `:status :pass`.

A failing result has:

- `:status :fail`
- `:message`, the first failure message
- `:failures`, all recorded failures for that test

If a test body throws an unexpected runtime error, proof records an error result
and continues with the remaining tests:

- `:status :error`
- `:message`, the runtime error text

## Reporting

The default reporter is `:simple`, which streams one line per test as it runs:

```text
  PASS addition
  FAIL bad-math
  ERROR division-error
```

Set `:durations? true` to include each test's elapsed time in the streamed
report:

```lisp
(run-selected {:durations? true})
```

```text
  PASS addition (0ms)
```

Package-driven runs can use the tree reporter:

```lisp
{:config {proof {:test-roots ["test"]
                 :reporter :tree}}}
```

The same setting can be supplied on the command line when running proof as a
package tool:

```sh
roo proof --reporter tree --durations
```

That groups streamed results by source file:

```text
test/app/checkout-test.roo
├── PASS - checkout-total
└── FAIL - checkout-discount
```

With durations enabled:

```text
test/app/checkout-test.roo
├── PASS - checkout-total (1ms)
└── FAIL - checkout-discount (0ms)
```

Reporter behavior is implemented in ordinary Roo namespaces:

- `proof.reporter` contains reporter selection and summary printing.
- `proof.reporter.common` contains shared result-detail, duration, and
  file-display functions.
- `proof.reporter.simple` streams the default one-line-per-test report.
- `proof.reporter.tree` streams grouped output by test file.

`proof.reporter` exposes summary a summary facade for reporters:

- `status-count`
- `result-summary`
- `summary-text`
- `print!`

For example:

```lisp
(let [results (run-selected {:filter "*checkout*"})
      summary (proof.reporter/result-summary results)]
  (is (= 0 (:failed summary))))
```

## Package Tests

When proof is a dependency, the `roo` binary can launch proof through package
tool dispatch:

```lisp
{:name my-package
 :version "0.1.0"
 :dependencies {proof "file:../path/to/proof"}
 :load-roots ["src" "test"]}
```

Then run:

```sh
roo proof
roo proof test/my-package/smoke-test.roo
```

By default, proof discovers and loads `.roo` files under the package's
`test/` directory, then runs the registered tests.
Positional arguments add test paths for the run. Each path may be a test
directory or a single `.roo` test file.

Test namespaces should require `proof.core` and define tests:

```lisp
(ns my-package.tests
  (:require proof.core
            my-package.core))

(clear!)

(deftest works
  (is (= 42 (my-package.core/answer))))
```

If tests live elsewhere, configure proof in `package.edn`:

```lisp
{:name my-package
 :dependencies {proof "file:../path/to/proof"}
 :load-roots ["src" "test" "integration"]
 :config {proof {:test-roots ["test" "integration"]}}}
```

The same config map can select tests for `roo proof`:

```lisp
{:name my-package
 :dependencies {proof "file:../path/to/proof"}
 :load-roots ["src" "test"]
 :config {proof {:test-roots ["test"]
                 :namespace "my-package.checkout"
                 :include-sub-namespaces? true
                 :filter "*discount*"
                 :reporter :tree}}}
```

Use a vector to select multiple namespaces:

```lisp
{:config {proof {:namespace ["my-package.checkout"
                             "my-package.profile"]}}}
```

Command-line flags override the `package.edn` values for a single run:

```sh
roo proof --test-root test \
          --filter '*discount*' \
          -n my-package.checkout \
          --include-sub-namespaces \
          --reporter tree
```

Use `roo proof --help` to print the proof-specific options without loading or
running tests.

Supported flags are:

- `--help` or `-h`
- `--test-root <path>`, `--test-root=<path>`, or the existing `--test-roots`
  alias; repeat either spelling to provide multiple roots
- positional `<test-path>` arguments; repeat them to provide test directories or `.roo` files
- `--filter <pattern>` or `--filter=<pattern>`
- `--namespace <namespace>`, `--namespace=<namespace>`, or `-n <namespace>`; repeat it to provide multiple namespaces
- `--include-sub-namespaces`, `--include-sub-namespaces=true|false`, and `--no-include-sub-namespaces`
- `--reporter simple|tree` or `--reporter=simple|tree`
- `--fixture-root <path>` or `--fixture-root=<path>`
- `--durations`, `--durations=true|false`, and `--no-durations`

Proof tests can also be run manually from Roo code by loading test namespaces and
calling `(run)` yourself.
