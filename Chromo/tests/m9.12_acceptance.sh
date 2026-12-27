#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
"$ROOT/tests/m9.3_acceptance.sh" "$CH"
"$ROOT/tests/m9.6_acceptance.sh" "$CH"
"$ROOT/tests/m9.9_acceptance.sh" "$CH"
"$ROOT/tests/m9.10_acceptance.sh" "$CH"
"$ROOT/tests/m9.11_acceptance.sh" "$CH"
"$ROOT/tests/run_tests.sh" "$CH"
echo '[M9.12] Consolidated M9.1-M9.11 release acceptance: PASS'
