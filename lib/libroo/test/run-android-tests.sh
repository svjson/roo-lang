#!/bin/sh
set -eu

build_dir=$1
ndk_dir=$2
device_dir=/data/local/tmp/roo-tests
test_binary="$build_dir/lib/libroo/test/testroo"
library_dir="$build_dir/lib/libroo"
cxx_shared=$(find "$ndk_dir/toolchains/llvm/prebuilt" -type f \
  -path '*/sysroot/usr/lib/x86_64-linux-android/libc++_shared.so' -print -quit)

test -f "$test_binary"
test -f "$library_dir/libroo.so"
test -n "$cxx_shared"

abi=$(adb shell getprop ro.product.cpu.abi | tr -d '\r')
if [ "$abi" != x86_64 ]; then
  printf 'Expected an Android x86_64 device, got %s\n' "$abi" >&2
  exit 1
fi

adb shell "mkdir -p $device_dir/tmp"
adb push "$test_binary" "$device_dir/testroo" >/dev/null
adb push "$(readlink -f "$library_dir/libroo.so")" "$device_dir/libroo.so" >/dev/null
if [ -f "$library_dir/libroo.so.0" ]; then
  adb push "$(readlink -f "$library_dir/libroo.so.0")" "$device_dir/libroo.so.0" >/dev/null
fi
adb push "$cxx_shared" "$device_dir/libc++_shared.so" >/dev/null

adb shell "chmod 755 $device_dir/testroo && cd $device_dir && TMPDIR=$device_dir/tmp HOME=$device_dir LD_LIBRARY_PATH=$device_dir ./testroo --gtest_brief=1"
