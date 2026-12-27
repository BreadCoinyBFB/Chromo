#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")" && pwd)
BUILD="$ROOT/build-m13.6"
cmake -S "$ROOT" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD" --parallel 2
"$ROOT/tests/m13.6_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/m13.3_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/m12.12_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/run_tests.sh" "$BUILD/chromo"
echo 'Chromo M13.6 build and regression: PASS'
