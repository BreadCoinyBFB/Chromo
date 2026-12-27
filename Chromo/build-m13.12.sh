#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cmake -S "$ROOT" -B "$ROOT/build-m13.12" -DCMAKE_BUILD_TYPE=Release
cmake --build "$ROOT/build-m13.12" -j2
"$ROOT/tests/m13.12_acceptance.sh" "$ROOT/build-m13.12/chromo"
"$ROOT/tests/run_tests.sh" "$ROOT/build-m13.12/chromo"
