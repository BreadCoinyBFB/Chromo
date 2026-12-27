#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cmake -S "$ROOT" -B "$ROOT/build-m13.9" -DCMAKE_BUILD_TYPE=Release
cmake --build "$ROOT/build-m13.9" -j2
"$ROOT/tests/m13.9_acceptance.sh" "$ROOT/build-m13.9/chromo"
"$ROOT/tests/run_tests.sh" "$ROOT/build-m13.9/chromo"
