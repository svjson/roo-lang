#!/usr/bin/env sh
set -eu

ROOT_DIR="${1:?repo root required}"
ROO="${ROO_BIN:-$ROOT_DIR/build/roo}"
ROOC="${ROOC_BIN:-$ROOT_DIR/build/rooc}"
PACKAGE_STAGE_ROOT="${ROO_PACKAGE_STAGE_ROOT:-$ROOT_DIR/build/package-stage/pkg}"
LOOM_PACKAGE="$PACKAGE_STAGE_ROOT/loom"
LOOM_REPO="$ROOT_DIR/build/loom-test-repo"
LOOM_LINK_REPO="$ROOT_DIR/build/loom-link-test-repo"
LOOM_INIT_DIR="$ROOT_DIR/build/loom-init-test-package"
PROOF_REPO="$ROOT_DIR/build/loom-proof-test-repo"
BOOTSTRAP_TEST_ROOT="$ROOT_DIR/build/loom-bootstrap-dependency-test"
PROOF_NATIVE_LIBRARY=libproof-native.so
LOOM_BINARY=loom

fail()
{
  printf '%s\n' "loom CLI test failed: $1" >&2
  exit 1
}

assert_file()
{
  test -f "$1" || fail "expected file to exist: $1"
}

assert_symlink()
{
  test -L "$1" || fail "expected symlink to exist: $1"
}

assert_not_exists()
{
  test ! -e "$1" || fail "expected path not to exist: $1"
}

assert_eq()
{
  label=$1
  expected=$(printf '%s' "$2" | tr -d '\r')
  actual=$(printf '%s' "$3" | tr -d '\r')
  if [ "$actual" != "$expected" ]; then
    printf '%s\n' "loom CLI test failed: $label" >&2
    printf '%s\n' "expected:" >&2
    printf '%s\n' "$expected" >&2
    printf '%s\n' "actual:" >&2
    printf '%s\n' "$actual" >&2
    exit 1
  fi
}

manifest_contents()
{
  tr -d '\r' < "$1"
}

display_path()
{
  case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
      if command -v cygpath >/dev/null 2>&1; then
        cygpath -m "$1"
        return
      fi
      ;;
  esac
  printf '%s\n' "$1"
}

expected_init_manifest()
{
  printf '%s\n' \
    "{:name cli-sample" \
    " :version \"0.2.0\"" \
    " :dependencies []" \
    " :load-roots [\"src\"]}"
}

case "$(uname -s)" in
  Darwin) PROOF_NATIVE_LIBRARY=libproof-native.dylib ;;
  MINGW*|MSYS*|CYGWIN*)
    PROOF_NATIVE_LIBRARY=proof-native.dll
    LOOM_BINARY=loom.exe
    ;;
esac

printf '%s\n' "==> Testing loom proof suite"
(
  cd "$LOOM_PACKAGE/test"
  "$ROO" proof
)

printf '%s\n' "==> Testing loom install/list/info/deps"
cmake -E rm -rf "$LOOM_REPO"
"$ROO" "$LOOM_PACKAGE" install "$LOOM_PACKAGE" --package-repository "$LOOM_REPO" --force

assert_file "$LOOM_REPO/loom/0.1.0/package.edn"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/core.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/deps.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/init.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/install.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/link.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/uninstall.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/list.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/command/info.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/common/args.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/common/dependency-graph.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/common/files.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/common/manifest.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/common/package-spec.roo"
assert_file "$LOOM_REPO/loom/0.1.0/src/loom/common/repository.roo"

if ! LIST_OUTPUT=$("$ROO" "$LOOM_PACKAGE" list --package-repository "$LOOM_REPO"); then
  fail "loom list command failed"
fi
assert_eq "loom list output" "loom@0.1.0" "$LIST_OUTPUT"
"$ROO" "$LOOM_PACKAGE" info loom@0.1.0 --package-repository "$LOOM_REPO"
if ! DEPS_OUTPUT=$("$ROO" "$LOOM_PACKAGE" deps "$LOOM_PACKAGE" --package-repository "$LOOM_REPO" --flat); then
  fail "loom deps --flat command failed"
fi
assert_eq "loom deps --flat output" "lookup@0.1.0" "$DEPS_OUTPUT"
if ! DEPS_DEV_OUTPUT=$("$ROO" "$LOOM_PACKAGE" deps "$LOOM_PACKAGE" --package-repository "$LOOM_REPO" --scope dev --flat); then
  fail "loom deps --scope dev --flat command failed"
fi
assert_eq "loom deps --scope dev --flat output" "proof@0.1.0" "$DEPS_DEV_OUTPUT"
if ! DEPS_ALL_OUTPUT=$("$ROO" "$LOOM_PACKAGE" deps "$LOOM_PACKAGE" --package-repository "$LOOM_REPO" --scope all --flat); then
  fail "loom deps --scope all --flat command failed"
fi
assert_eq "loom deps --scope all --flat output" \
  "lookup@0.1.0
proof@0.1.0" \
  "$DEPS_ALL_OUTPUT"
if DEPS_INVALID_OUTPUT=$("$ROO" "$LOOM_PACKAGE" deps "$LOOM_PACKAGE" --scope other 2>&1); then
  fail "loom deps accepted unsupported scope"
fi
assert_eq "loom deps unsupported scope output" \
  "loom: unsupported dependency scope: other" \
  "$DEPS_INVALID_OUTPUT"

printf '%s\n' "==> Testing loom init"
cmake -E rm -rf "$LOOM_INIT_DIR"
"$ROO" "$LOOM_PACKAGE" init "$LOOM_INIT_DIR" --name cli-sample --version 0.2.0
assert_file "$LOOM_INIT_DIR/package.edn"
assert_eq "loom init package.edn contents" \
  "$(expected_init_manifest)" \
  "$(manifest_contents "$LOOM_INIT_DIR/package.edn")"
if ! INIT_EXISTS_OUTPUT=$("$ROO" "$LOOM_PACKAGE" init "$LOOM_INIT_DIR" --name overwritten); then
  fail "loom init existing-manifest command failed"
fi
assert_eq "loom init existing-manifest output" \
  "loom: package manifest already exists: $(display_path "$LOOM_INIT_DIR/package.edn")" \
  "$INIT_EXISTS_OUTPUT"
assert_eq "loom init preserves existing package.edn contents" \
  "$(expected_init_manifest)" \
  "$(manifest_contents "$LOOM_INIT_DIR/package.edn")"

printf '%s\n' "==> Testing loom link/uninstall"
cmake -E rm -rf "$LOOM_LINK_REPO"
"$ROO" "$LOOM_PACKAGE" link "$LOOM_PACKAGE" --package-repository "$LOOM_LINK_REPO"
assert_symlink "$LOOM_LINK_REPO/loom/0.1.0"
if ! LINK_LIST_OUTPUT=$("$ROO" "$LOOM_PACKAGE" list --package-repository "$LOOM_LINK_REPO"); then
  fail "loom list linked repo command failed"
fi
assert_eq "loom list linked repo output" \
  "loom@0.1.0" \
  "$LINK_LIST_OUTPUT"
"$ROO" "$LOOM_PACKAGE" uninstall loom@0.1.0 --package-repository "$LOOM_LINK_REPO"
assert_not_exists "$LOOM_LINK_REPO/loom/0.1.0"

cmake -E touch "$LOOM_REPO/loom/0.1.0/stale-file"
"$ROO" "$LOOM_PACKAGE" install "$LOOM_PACKAGE" --package-repository "$LOOM_REPO"
assert_not_exists "$LOOM_REPO/loom/0.1.0/stale-file"

"$ROO" "$LOOM_PACKAGE" uninstall loom@0.1.0 --package-repository "$LOOM_REPO"
assert_not_exists "$LOOM_REPO/loom/0.1.0/package.edn"

printf '%s\n' "==> Testing loom native package install"
cmake -E rm -rf "$PROOF_REPO"
"$ROO" "$LOOM_PACKAGE" install "$PACKAGE_STAGE_ROOT/proof" --package-repository "$PROOF_REPO" --force
assert_file "$PROOF_REPO/proof/0.1.0/package.edn"
assert_file "$PROOF_REPO/proof/0.1.0/native/$PROOF_NATIVE_LIBRARY"

printf '%s\n' "==> Testing dependency-bearing Loom bootstrap"
cmake -E rm -rf "$BOOTSTRAP_TEST_ROOT"
cmake -E make_directory "$BOOTSTRAP_TEST_ROOT/packages/loom"
cmake -E copy_directory "$LOOM_PACKAGE/src" "$BOOTSTRAP_TEST_ROOT/packages/loom/src"
cmake -E copy_directory \
  "$PACKAGE_STAGE_ROOT/cli-trooper" \
  "$BOOTSTRAP_TEST_ROOT/packages/cli-trooper"
cmake -E copy_directory \
  "$PACKAGE_STAGE_ROOT/lookup" \
  "$BOOTSTRAP_TEST_ROOT/packages/lookup"
printf '%s\n' \
  "{:name loom" \
  " :version \"0.1.0\"" \
  " :description \"Bootstrap dependency fixture.\"" \
  " :dependencies {cli-trooper \"0.1.0\" lookup \"0.1.0\"}" \
  " :load-roots [\"src\"]" \
  " :main loom.core/main}" \
  > "$BOOTSTRAP_TEST_ROOT/packages/loom/package.edn"

cmake -E env HOME="$BOOTSTRAP_TEST_ROOT/home" \
  "$ROO" \
  "$BOOTSTRAP_TEST_ROOT/packages/loom" \
  bootstrap \
  "$BOOTSTRAP_TEST_ROOT/packages/loom" \
  --source-root "$BOOTSTRAP_TEST_ROOT/packages" \
  --package-repository "$BOOTSTRAP_TEST_ROOT/repository"
assert_file "$BOOTSTRAP_TEST_ROOT/repository/cli-trooper/0.1.0/package.edn"
assert_file "$BOOTSTRAP_TEST_ROOT/repository/lookup/0.1.0/package.edn"
cmake -E rm -rf "$BOOTSTRAP_TEST_ROOT/packages/cli-trooper"
cmake -E rm -rf "$BOOTSTRAP_TEST_ROOT/packages/lookup"

cmake -E env HOME="$BOOTSTRAP_TEST_ROOT/home" \
  "$ROOC" \
  build \
  "$BOOTSTRAP_TEST_ROOT/packages/loom" \
  --package-repository "$BOOTSTRAP_TEST_ROOT/repository" \
  --build-dir "$BOOTSTRAP_TEST_ROOT/compiled" \
  --name loom
assert_file "$BOOTSTRAP_TEST_ROOT/compiled/build/$LOOM_BINARY"
"$BOOTSTRAP_TEST_ROOT/compiled/build/$LOOM_BINARY" --help >/dev/null
