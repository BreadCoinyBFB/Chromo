#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cmake -S "$ROOT" -B "$ROOT/build-m14.6" -DCMAKE_BUILD_TYPE=Release
cmake --build "$ROOT/build-m14.6" -j2
"$ROOT/tests/m14.3_acceptance.sh" "$ROOT/build-m14.6/chromo"
"$ROOT/tests/m14.6_acceptance.sh" "$ROOT/build-m14.6/chromo"
"$ROOT/tests/run_tests.sh" "$ROOT/build-m14.6/chromo"
