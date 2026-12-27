#!/usr/bin/env bash
# One-command, pinned OpenHarmony Ark toolchain + Chromo build for Termux/aarch64.
# Usage: scripts/build-chromo.sh [build-dir] [jobs]
set -euo pipefail

ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD_DIR=${1:-"$ROOT/build"}
JOBS=${2:-2}
REF=${CHROMO_ARK_REF:-OpenHarmony-v6.1-Release}

case "$JOBS" in
  ''|*[!0-9]*) echo "jobs must be a positive integer" >&2; exit 64 ;;
esac
[ "$JOBS" -gt 0 ] || { echo "jobs must be greater than zero" >&2; exit 64; }
case "$BUILD_DIR" in /*) ;; *) BUILD_DIR="$ROOT/$BUILD_DIR" ;; esac

need() { command -v "$1" >/dev/null 2>&1 || { echo "Missing build dependency: $1" >&2; exit 69; }; }
for tool in git cmake ninja clang clang++ ruby python3 protoc; do need "$tool"; done

echo "[1/8] Restoring pinned OpenHarmony sources ($REF)"
cd "$ROOT"
scripts/pin-sources.sh "$REF"

echo "[2/8] Generating Panda base headers"
scripts/gen-base.sh "$BUILD_DIR"

echo "[3/8] Generating ABC/ISA headers"
scripts/gen-pandafile.sh "$BUILD_DIR"

echo "[4/8] Resolving the upstream Ark runtime source graph"
scripts/extract-ecma-sources.sh "$BUILD_DIR"

echo "[5/8] Generating the upstream assembler"
scripts/gen-assembler.sh "$BUILD_DIR"

echo "[6/8] Generating the ArkTS frontend and protobuf sources"
scripts/gen-frontend.sh "$BUILD_DIR"
scripts/extract-frontend-sources.sh "$BUILD_DIR"

echo "[7/8] Configuring the coordinated Chromo + upstream Ark build"
cmake -S "$ROOT" -B "$BUILD_DIR" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCHROMO_BUILD_ARK=ON \
  -DCHROMO_ARK_INTL=ON

echo "[8/8] Building Chromo, ark_js_vm, pandasm, and es2abc ($JOBS job(s))"
cmake --build "$BUILD_DIR" --parallel "$JOBS" --target chromo ark_js_vm pandasm es2abc

for bin in chromo ark_js_vm pandasm es2abc; do
  [ -x "$BUILD_DIR/$bin" ] || { echo "Build did not produce executable: $BUILD_DIR/$bin" >&2; exit 70; }
done

echo
echo "[verification] Running Chromo host regression suite"
"$ROOT/tests/run_tests.sh" "$BUILD_DIR/chromo"
"$ROOT/tests/m14.3_acceptance.sh" "$BUILD_DIR/chromo"
"$ROOT/tests/m14.6_acceptance.sh" "$BUILD_DIR/chromo"
"$ROOT/tests/m14.7_acceptance.sh" "$BUILD_DIR/chromo"
"$ROOT/tests/m14.7_decoder_operand_regression.sh" "$BUILD_DIR/chromo"
if [ -n "${CHROMO_HAP_FIXTURE:-}" ]; then
  "$ROOT/tests/m14.8_embedded_ark_gate.sh" "$BUILD_DIR/chromo" "$CHROMO_HAP_FIXTURE"
else
  "$ROOT/tests/m14.8_embedded_ark_gate.sh" "$BUILD_DIR/chromo"
fi

if [ -n "${CHROMO_HAP_FIXTURE:-}" ]; then
  [ -f "$CHROMO_HAP_FIXTURE" ] || { echo "CHROMO_HAP_FIXTURE does not exist: $CHROMO_HAP_FIXTURE" >&2; exit 66; }
  echo "[verification] Running real-HAP compatibility diagnostic (not launch acceptance)"
  set +e
  "$ROOT/tests/m14.7_real_hap_diagnostic.sh" "$BUILD_DIR/chromo" "$CHROMO_HAP_FIXTURE"
  diagnostic_rc=$?
  set -e
  if [ "$diagnostic_rc" -ne 0 ]; then
    echo "Real-HAP diagnostic reports compatibility blockers (expected until full execution is implemented)."
  fi
fi

echo
echo "SOURCE AND TOOLCHAIN BUILD COMPLETE — HOST TESTS PASSED"
echo "Chromo       : $BUILD_DIR/chromo"
echo "Ark runtime  : $BUILD_DIR/ark_js_vm"
echo "Assembler    : $BUILD_DIR/pandasm"
echo "ArkTS/JS ABC : $BUILD_DIR/es2abc"
echo "Source pins  : $ROOT/arkcompiler/PINNED_REVISION"
echo
echo "IMPORTANT: this is not a completed HarmonyOS HAP emulator. The current Chromo process still does not embed the Ark VM or implement full Ability/framework/ArkUI execution. Do not treat a successful toolchain build as HAP launch acceptance."
