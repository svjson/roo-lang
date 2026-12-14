#!/bin/sh
set -eu

if [ "$#" -ne 5 ]; then
  printf 'usage: package-android-sdk.sh <stage-dir> <platform> <abi> <api> <ndk-version>\n' >&2
  exit 1
fi

stage_dir=$1
platform=$2
abi=$3
api=$4
ndk_version=$5
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
root_dir=$(CDPATH= cd -- "$script_dir/../.." && pwd)
version=$(sed -n '1p' "$root_dir/VERSION" | tr -d '[:space:]')
dist_dir=$(dirname -- "$stage_dir")
archive_name="roo-$version-$platform.tar.gz"
archive="$dist_dir/$archive_name"

case "$platform:$abi" in
  android-arm64:arm64-v8a) machine=AArch64 ;;
  android-x86_64:x86_64) machine=X86-64 ;;
  *) printf 'Android release platform and ABI do not match: %s %s\n' "$platform" "$abi" >&2; exit 1 ;;
esac

if [ "$(basename -- "$stage_dir")" != "roo-$version-$platform" ]; then
  printf 'Android SDK stage directory has the wrong name: %s\n' "$stage_dir" >&2
  exit 1
fi

for path in \
  include/roo/runtime.h \
  include/roo-package/manifest.h \
  lib/libroo.a \
  lib/libroo.so \
  lib/libroo-package.a \
  lib/libroo-package.so \
  lib/cmake/roo/rooConfig.cmake \
  lib/cmake/roo/rooTargets.cmake \
  lib/cmake/roo-package/roo-packageConfig.cmake \
  lib/cmake/roo-package/roo-packageTargets.cmake; do
  if [ ! -s "$stage_dir/$path" ]; then
    printf 'Android SDK is missing %s\n' "$path" >&2
    exit 1
  fi
done

for library in libroo.so libroo-package.so; do
  if ! readelf -h "$stage_dir/lib/$library" | grep -q "Machine:.*$machine"; then
    printf 'Android SDK library has the wrong architecture: %s\n' "$library" >&2
    exit 1
  fi
done

if [ -e "$stage_dir/bin/roo" ] || [ -e "$stage_dir/bin/rooc" ]; then
  printf 'Android SDK unexpectedly contains host tools\n' >&2
  exit 1
fi

cmake -E copy_if_different "$root_dir/LICENSE" "$stage_dir/LICENSE"
cmake -E copy_if_different "$root_dir/README.md" "$stage_dir/README.md"
printf '%s\n' "$version" > "$stage_dir/VERSION"
cat > "$stage_dir/ANDROID-SDK.txt" <<EOF
Roo Android SDK for $platform (ABI $abi, API $api).
Built with Android NDK $ndk_version and ANDROID_STL=c++_shared.

Use this directory as a CMake package prefix when cross-compiling for Android.
Build tools such as roo and rooc must run from a separate host installation.
Include libc++_shared.so from the matching Android NDK in the final APK.
EOF

revision=$(git -C "$root_dir" rev-parse --short=12 HEAD)
built_at=$(date -u '+%Y-%m-%dT%H:%M:%SZ')
cat > "$stage_dir/RELEASE.json" <<EOF
{
  "name": "roo",
  "version": "$version",
  "platform": "$platform",
  "android_abi": "$abi",
  "android_api": $api,
  "android_ndk": "$ndk_version",
  "android_stl": "c++_shared",
  "source_revision": "$revision",
  "built_at": "$built_at"
}
EOF

cmake -E rm -f "$archive"
cmake -E chdir "$dist_dir" cmake -E tar czf "$archive_name" "roo-$version-$platform"
cmake -E chdir "$dist_dir" sh -c 'sha256sum "$1" > SHA256SUMS' sh "$archive_name"

printf 'Android SDK archive: %s\n' "$archive"
