#!/bin/sh
set -eu

build_dir=$1
ndk_dir=$2
suite=$3
device_dir=$4
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
root_dir=$(CDPATH= cd -- "$script_dir/../.." && pwd)
library_dir="$build_dir/lib/libroo"
cxx_shared=$(find "$ndk_dir/toolchains/llvm/prebuilt" -type f \
  -path '*/sysroot/usr/lib/x86_64-linux-android/libc++_shared.so' -print -quit)

case "$suite" in
  testroo) test_binary="$build_dir/lib/libroo/test/testroo" ;;
  testsupport) test_binary="$build_dir/lib/libroo-support/test/testsupport" ;;
  testpackage) test_binary="$build_dir/lib/libroo-package/test/testpackage" ;;
  *) printf 'Unknown Android test suite: %s\n' "$suite" >&2; exit 1 ;;
esac

push_shared_library()
{
  source=$1
  name=$2
  test -f "$source"
  adb push "$(readlink -f "$source")" "$device_dir/$name" >/dev/null
  if [ -f "$source.0" ]; then
    adb push "$(readlink -f "$source.0")" "$device_dir/$name.0" >/dev/null
  fi
}

test -f "$test_binary"
test -f "$library_dir/libroo.so"
test -n "$cxx_shared"

abi=$(adb shell getprop ro.product.cpu.abi | tr -d '\r')
if [ "$abi" != x86_64 ]; then
  printf 'Expected an Android x86_64 device, got %s\n' "$abi" >&2
  exit 1
fi

adb shell "mkdir -p $device_dir/tmp"
adb push "$test_binary" "$device_dir/$suite" >/dev/null
push_shared_library "$library_dir/libroo.so" libroo.so
if [ "$suite" = testpackage ]; then
  package_test_dir="$build_dir/lib/libroo-package/test"
  push_shared_library "$build_dir/lib/libroo-package/libroo-package.so" libroo-package.so
  push_shared_library "$package_test_dir/libroo-package-test-native.so" libroo-package-test-native.so
  push_shared_library "$package_test_dir/libroo-package-test-incompatible-native.so" libroo-package-test-incompatible-native.so
  adb shell "mkdir -p $device_dir/package/tests"
  adb push "$root_dir/lib/libroo-package/test/tests/assets" "$device_dir/package/tests/" >/dev/null
fi
adb push "$cxx_shared" "$device_dir/libc++_shared.so" >/dev/null

adb shell "chmod 755 $device_dir/$suite && cd $device_dir && TMPDIR=$device_dir/tmp HOME=$device_dir LD_LIBRARY_PATH=$device_dir ./$suite"
