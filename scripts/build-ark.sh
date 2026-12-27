#!/usr/bin/env bash
# Restore the pinned OpenHarmony sources and build the genuine Ark VM + pandasm for Termux/AArch64.
# Usage: scripts/build-ark.sh [build-dir]
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=${1:-$ROOT/build-m14.7}
JOBS=${CHROMO_JOBS:-2}
REF=OpenHarmony-v6.1-Release

say() { printf '\n[Chromo Ark build] %s\n' "$*"; }
need() { command -v "$1" >/dev/null 2>&1 || { echo "Missing command: $1" >&2; exit 2; }; }

for c in git cmake ninja clang++ ruby python3 pkg-config readelf; do need "$c"; done
[ "$(uname -m)" = aarch64 ] || {
  echo "This build script targets Android/Termux AArch64; detected $(uname -m)." >&2
  exit 2
}

pkg-config --exists zlib || { echo 'Missing zlib development package; run: pkg install zlib' >&2; exit 2; }

# The source archive intentionally carries exact pins and build recipes, not 100+ MB upstream worktrees.
# Restore all five repositories at the recorded OpenHarmony release tag when any are absent.
if [ ! -f "$ROOT/third_party/arkcompiler_runtime_core/libpandabase/BUILD.gn" ] || \
   [ ! -f "$ROOT/third_party/arkcompiler_ets_runtime/ecmascript/js_vm/main.cpp" ] || \
   [ ! -f "$ROOT/third_party/bounds_checking_function/src/fscanf_s.c" ] || \
   [ ! -f "$ROOT/third_party/zlib/contrib/minizip/unzip.c" ]; then
  say "Fetching pinned OpenHarmony sources ($REF)"
  "$ROOT/scripts/pin-sources.sh" "$REF"
fi

# Verify every pin recorded by the source-restoration script before generating/building.
for p in \
  third_party/arkcompiler_runtime_core/libpandabase/BUILD.gn \
  third_party/arkcompiler_ets_runtime/ecmascript/js_vm/main.cpp \
  third_party/arkcompiler_ets_frontend/es2panda/aot/main.cpp \
  third_party/bounds_checking_function/src/fscanf_s.c \
  third_party/zlib/contrib/minizip/unzip.c; do
  [ -f "$ROOT/$p" ] || { echo "Pinned source missing: $p" >&2; exit 2; }
done

say 'Generating Ark runtime headers and source lists'
"$ROOT/scripts/gen-base.sh" "$BUILD"
"$ROOT/scripts/gen-pandafile.sh" "$BUILD"
"$ROOT/scripts/extract-ecma-sources.sh" "$BUILD"
"$ROOT/scripts/gen-assembler.sh" "$BUILD"

say 'Configuring Chromo + OpenHarmony Ark runtime'
cmake -S "$ROOT" -B "$BUILD" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCHROMO_BUILD_ARK=ON \
  -DCHROMO_ARK_INTL=ON

say "Building Chromo, ark_js_vm, and pandasm (jobs=$JOBS)"
cmake --build "$BUILD" --target chromo ark_js_vm pandasm --parallel "$JOBS"

for bin in chromo ark_js_vm pandasm; do
  [ -x "$BUILD/$bin" ] || { echo "Build did not produce executable: $BUILD/$bin" >&2; exit 3; }
done

say 'Checking the generated engine architecture'
readelf -h "$BUILD/ark_js_vm" | sed -n "1,18p"
"$BUILD/chromo" runtime ark inspect

say 'Running genuine Ark ABC execution acceptance'
"$ROOT/tests/m14.7_engine_acceptance.sh" "$BUILD"

say "Ark runtime build and execution acceptance: PASS ($BUILD)"
