#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cmake -S "$ROOT" -B "$ROOT/build-m14.3" -DCMAKE_BUILD_TYPE=Release
cmake --build "$ROOT/build-m14.3" -j2
"$ROOT/tests/m14.3_acceptance.sh" "$ROOT/build-m14.3/chromo"
"$ROOT/tests/run_tests.sh" "$ROOT/build-m14.3/chromo"
