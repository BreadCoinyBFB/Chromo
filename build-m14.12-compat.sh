#!/usr/bin/env bash
# Build the source-compatible Calc Demo native VNC surface without claiming Ark HAP execution.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD="$ROOT/build-m14.12-compat"
JOBS=${CHROMO_JOBS:-2}
cmake -S "$ROOT" -B "$BUILD" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_FLAGS_RELEASE='-O0 -DNDEBUG' \
  -DCHROMO_BUILD_ARK=OFF
cmake --build "$BUILD" --target chromo --parallel "$JOBS"
"$BUILD/chromo" vnc calc-demo-test
python3 "$ROOT/tests/m14.12_vnc_hap_transport.py" "$BUILD/chromo" "$ROOT/Calc_Demo.hap"
"$ROOT/tests/m14.12-vnc-hap-contract.sh"
echo '[M14.12] Calc Demo compatibility surface build: PASS'
echo '[M14.12] Original HAP ArkTS execution: NOT ACCEPTED'
