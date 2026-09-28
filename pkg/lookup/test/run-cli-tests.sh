#!/usr/bin/env sh
set -eu

ROOT_DIR="${1:?repo root required}"
ROO="${ROO_BIN:-$ROOT_DIR/build/roo}"
PACKAGE_STAGE_ROOT="${ROO_PACKAGE_STAGE_ROOT:-$ROOT_DIR/build/package-stage/pkg}"
LOOKUP_PACKAGE="$PACKAGE_STAGE_ROOT/lookup"

fail()
{
  printf '%s\n' "lookup CLI test failed: $1" >&2
  exit 1
}

assert_eq()
{
  label=$1
  expected=$(printf '%s' "$2" | tr -d '\r')
  actual=$(printf '%s' "$3" | tr -d '\r')
  if [ "$actual" != "$expected" ]; then
    printf '%s\n' "lookup CLI test failed: $label" >&2
    printf '%s\n' "expected:" >&2
    printf '%s\n' "$expected" >&2
    printf '%s\n' "actual:" >&2
    printf '%s\n' "$actual" >&2
    exit 1
  fi
}

printf '%s\n' "==> Testing lookup proof suite"
(
  cd "$LOOKUP_PACKAGE"
  "$ROO" proof
)

printf '%s\n' "==> Testing lookup help/version"
if ! HELP_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" --help); then
  fail "lookup --help command failed"
fi
assert_eq "lookup --help output" \
  "lookup: build Roo symbol index artifacts

Usage: lookup index [<package-dir>] [--root <dir>]... [--exclude <path>]... [--scope <main|dev|all>] [-x <extractor>]... [-o,--out <file>] [--package-name <name>] [--package-version <version>] [--package-description <text>] [--state <dir>] [--update <file>]... [--emit-delta <edn>]
       lookup audit <index-file|source-root|package-dir> [--root <dir>]... [--exclude <path>]... [-o,--output-format <edn|text>] [--require-summary] [--require-param-docs] [--require-signatures] [--allow-zero-arity <symbol>]... [--fail-on <warning|error>]
       lookup thing-at <package-dir> <file> <line> <column> [--scope <main|dev|all>]

Extractors: forms, symbols, native
Default: symbols for packages, native for roots
Roots are scanned by applicable extractors; excludes skip paths and subtrees
Package scope selects main, dev, or all manifest source roots
Additional roots are independent of package scope" \
  "$HELP_OUTPUT"

if ! VERSION_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" --version); then
  fail "lookup --version command failed"
fi
assert_eq "lookup --version output" \
  "lookup 0.1.0" \
  "$VERSION_OUTPUT"

printf '%s\n' "==> Testing lookup index"
if ! INDEX_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" index "$LOOKUP_PACKAGE"); then
  fail "lookup index command failed"
fi
case "$INDEX_OUTPUT" in
  *":format :roo/symbol-index"*":package {:name \"lookup\""*":qualified-name \"lookup.cli/main\""*) ;;
  *)
    printf '%s\n' "unexpected lookup index output:" >&2
    printf '%s\n' "$INDEX_OUTPUT" >&2
    fail "lookup index output"
    ;;
esac

SCOPED_PACKAGE="$LOOKUP_PACKAGE/test/assets/scoped-package"
if ! SCOPED_INDEX_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" index --scope all "$SCOPED_PACKAGE"); then
  fail "lookup index --scope all command failed"
fi
case "$SCOPED_INDEX_OUTPUT" in
  *":qualified-name \"scoped-package.main/main-value\""*":qualified-name \"scoped-package.dev/dev-value\""*) ;;
  *)
    printf '%s\n' "unexpected lookup index --scope all output:" >&2
    printf '%s\n' "$SCOPED_INDEX_OUTPUT" >&2
    fail "lookup index --scope all output"
    ;;
esac

if ! FORMS_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" index -x forms "$LOOKUP_PACKAGE"); then
  fail "lookup index -x forms command failed"
fi
case "$FORMS_OUTPUT" in
  *":format :roo/source-forms"*":package {:name \"lookup\""*":sources ["*) ;;
  *)
    printf '%s\n' "unexpected lookup forms index output:" >&2
    printf '%s\n' "$FORMS_OUTPUT" >&2
    fail "lookup index -x forms output"
    ;;
esac

OUT_FILE="/tmp/lookup-index-output-$$.edn"
rm -f "$OUT_FILE"
if ! "$ROO" "$LOOKUP_PACKAGE" index -o "$OUT_FILE" "$LOOKUP_PACKAGE"; then
  fail "lookup index -o command failed"
fi
if [ ! -s "$OUT_FILE" ]; then
  fail "lookup index -o did not write output"
fi
OUT_CONTENT=$(cat "$OUT_FILE")
rm -f "$OUT_FILE"
case "$OUT_CONTENT" in
  *":format :roo/symbol-index"*":package {:name \"lookup\""*) ;;
  *)
    printf '%s\n' "unexpected lookup index -o file output:" >&2
    printf '%s\n' "$OUT_CONTENT" >&2
    fail "lookup index -o output"
    ;;
esac

if ! NATIVE_ROOT_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" index --root "$LOOKUP_PACKAGE"/test/assets --exclude "$LOOKUP_PACKAGE"/test/assets/native-package --exclude "$LOOKUP_PACKAGE"/test/assets/native-package-split-source); then
  fail "lookup index --root command failed"
fi
case "$NATIVE_ROOT_OUTPUT" in
  *":origin {:kind :roots"*":excludes ["*":qualified-name \"extra.native/read!\""*":summary \"Read data from an external native source root.\""*) ;;
  *)
    printf '%s\n' "unexpected lookup index --root output:" >&2
    printf '%s\n' "$NATIVE_ROOT_OUTPUT" >&2
    fail "lookup index --root output"
    ;;
esac
case "$NATIVE_ROOT_OUTPUT" in
  *"sample.native/read!"*)
    printf '%s\n' "excluded native source appeared in lookup index --root output:" >&2
    printf '%s\n' "$NATIVE_ROOT_OUTPUT" >&2
    fail "lookup index --root exclude output"
    ;;
esac

if "$ROO" "$LOOKUP_PACKAGE" index --scope dev --root "$LOOKUP_PACKAGE"/test/assets >/dev/null 2>&1; then
  fail "lookup accepted non-main scope for a root-only index"
fi

printf '%s\n' "==> Testing lookup audit"
AUDIT_FILE="/tmp/lookup-audit-input-$$.edn"
AUDIT_ERROR_FILE="/tmp/lookup-audit-error-$$.txt"
printf '%s\n' '{:format :roo/symbol-index :version 1 :symbols [{:id "sample/missing" :qualified-name "sample/missing" :kind :function :summary nil :signatures [{:display "(missing value)" :params [{:name "value"}]}]}]}' > "$AUDIT_FILE"
if AUDIT_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" audit --require-summary --require-param-docs --require-signatures --fail-on warning "$AUDIT_FILE" 2>"$AUDIT_ERROR_FILE"); then
  rm -f "$AUDIT_FILE"
  rm -f "$AUDIT_ERROR_FILE"
  fail "lookup audit command did not fail"
fi
rm -f "$AUDIT_FILE"
AUDIT_ERROR=$(cat "$AUDIT_ERROR_FILE")
rm -f "$AUDIT_ERROR_FILE"
case "$AUDIT_OUTPUT" in
  *":format :roo/lookup-audit"*":kind :missing-doc-summary"*":kind :missing-param-doc"*":failed? true"*) ;;
  *)
    printf '%s\n' "unexpected lookup audit output:" >&2
    printf '%s\n' "$AUDIT_OUTPUT" >&2
    fail "lookup audit output"
    ;;
esac
case "$AUDIT_ERROR" in
  *"lookup audit failed"*) ;;
  *)
    printf '%s\n' "unexpected lookup audit error:" >&2
    printf '%s\n' "$AUDIT_ERROR" >&2
    fail "lookup audit failure message"
    ;;
esac

AUDIT_FILE="/tmp/lookup-audit-input-$$.edn"
printf '%s\n' '{:format :roo/symbol-index :version 1 :symbols [{:id "sample/missing" :qualified-name "sample/missing" :kind :function :summary nil :signatures [{:display "(missing value)" :params [{:name "value"}]}]}]}' > "$AUDIT_FILE"
if ! AUDIT_TEXT_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" audit -o text --require-summary --require-param-docs --require-signatures "$AUDIT_FILE"); then
  rm -f "$AUDIT_FILE"
  fail "lookup audit text command failed"
fi
rm -f "$AUDIT_FILE"
case "$AUDIT_TEXT_OUTPUT" in
  *"lookup audit: 2 diagnostics"*\
*"warning missing-doc-summary sample/missing: Missing documentation summary."*\
*"warning missing-param-doc sample/missing: Missing parameter documentation. [(missing value), param: value]"*\
*"lookup audit: passed"*) ;;
  *)
    printf '%s\n' "unexpected lookup audit text output:" >&2
    printf '%s\n' "$AUDIT_TEXT_OUTPUT" >&2
    fail "lookup audit text output"
    ;;
esac

if ! AUDIT_ROOT_OUTPUT=$("$ROO" "$LOOKUP_PACKAGE" audit --require-summary --require-param-docs --require-signatures "$LOOKUP_PACKAGE"/test/assets --exclude "$LOOKUP_PACKAGE"/test/assets/native-package --exclude "$LOOKUP_PACKAGE"/test/assets/native-package-split-source); then
  fail "lookup audit source-root command failed"
fi
case "$AUDIT_ROOT_OUTPUT" in
  *":format :roo/lookup-audit"*":diagnostics []"*":failed? false"*) ;;
  *)
    printf '%s\n' "unexpected lookup audit source-root output:" >&2
    printf '%s\n' "$AUDIT_ROOT_OUTPUT" >&2
    fail "lookup audit source-root output"
    ;;
esac

printf '%s\n' "==> Testing lookup thing-at"
if ! THING_AT_OUTPUT=$(printf '(ns sample.core)\n(let [command-value 1]\n  command-value)\n' | "$ROO" "$LOOKUP_PACKAGE" thing-at . src/sample.roo 3 3); then
  fail "lookup thing-at command failed"
fi
case "$THING_AT_OUTPUT" in
  *":status :ok"*":text \"command-value\""*":role :local-reference"*":signature \"local binding\""*) ;;
  *)
    printf '%s\n' "unexpected lookup thing-at output:" >&2
    printf '%s\n' "$THING_AT_OUTPUT" >&2
    fail "lookup thing-at output"
    ;;
esac

if ! SCOPED_THING_AT_OUTPUT=$(printf '(ns sample (:require scoped-package.dev))\n' | "$ROO" "$LOOKUP_PACKAGE" thing-at --scope all "$SCOPED_PACKAGE" src/sample.roo 1 22); then
  fail "lookup thing-at --scope all command failed"
fi
case "$SCOPED_THING_AT_OUTPUT" in
  *":kind :namespace"*":name \"scoped-package.dev\""*":path \"test/dev.roo\""*) ;;
  *)
    printf '%s\n' "unexpected lookup thing-at --scope all output:" >&2
    printf '%s\n' "$SCOPED_THING_AT_OUTPUT" >&2
    fail "lookup thing-at --scope all output"
    ;;
esac
