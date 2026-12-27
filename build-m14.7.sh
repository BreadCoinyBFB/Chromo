#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD="$ROOT/build-m14.7"

# M14.7 requires the genuine OpenHarmony Ark runtime; the C++ host alone is not acceptance.
"$ROOT/scripts/build-ark.sh" "$BUILD"

"$ROOT/tests/m14.7_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/m14.3_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/m14.6_acceptance.sh" "$BUILD/chromo"
"$ROOT/tests/run_tests.sh" "$BUILD/chromo"
echo '[M14.7] Full runtime-backed milestone acceptance: PASS'
