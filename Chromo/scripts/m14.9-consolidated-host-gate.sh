#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD_DIR=${1:-"$ROOT/build-m14.9-host"}
case "$BUILD_DIR" in /*) ;; *) BUILD_DIR="$ROOT/$BUILD_DIR" ;; esac
cmake -S "$ROOT" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --parallel "${CHROMO_JOBS:-2}" --target chromo
"$ROOT/tests/run_tests.sh" "$BUILD_DIR/chromo"
bash "$ROOT/tests/m14.9_increment_13_invocation_adapter_contract.sh"
bash "$ROOT/tests/m14.9_increment_14_lifecycle_surface_contract.sh"
bash "$ROOT/tests/m14.9_increment_15_noarg_invocation_contract.sh"
echo "HOST GATE PASSED. This is not Ark-enabled or original-HAP launch acceptance."
