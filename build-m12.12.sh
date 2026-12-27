#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")" && pwd)
BUILD="$ROOT/build-m12.12"
cmake -S "$ROOT" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD" --parallel 2
"$ROOT/tests/m12.12_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/m11.12_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/run_tests.sh" "$BUILD/chromo"
echo 'Chromo M12.12 build and regression: PASS'
