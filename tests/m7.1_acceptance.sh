#!/usr/bin/env bash
# Chromo M7.1 runtime architecture acceptance. Usage: tests/m7.1_acceptance.sh /path/to/chromo
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m7.1_acceptance.sh /path/to/chromo}")"
[ -x "$CH" ] || { echo "error: binary is not executable: $CH" >&2; exit 2; }
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

printf '%s\n' '[M7.1] Running complete regression suite'
"$ROOT/tests/run_tests.sh" "$CH"
printf '%s\n' '[M7.1] Checking runtime architecture inspection'
"$CH" runtime inspect >"$TMP/inspect.txt"
grep -q 'Chromo Ark Runtime Architecture (M7.1)' "$TMP/inspect.txt"
grep -q 'Execution engine          : NOT IMPLEMENTED' "$TMP/inspect.txt"
grep -q 'ABC/HAP execution         : NOT ESTABLISHED' "$TMP/inspect.txt"
printf '%s\n' '[M7.1] Checking lifecycle and context demonstration'
"$CH" runtime demo >"$TMP/demo.txt"
grep -q 'initialize    : PASS (INITIALIZED)' "$TMP/demo.txt"
grep -q 'context       : PASS' "$TMP/demo.txt"
grep -q 'shutdown      : PASS (STOPPED)' "$TMP/demo.txt"
grep -q 'bytecode      : NOT EXECUTED' "$TMP/demo.txt"
printf '%s\n' '[M7.1] Checking runtime state/configuration invariants'
c++ -std=c++17 -Wall -Wextra -I"$ROOT/include" \
  "$ROOT/tests/test_ark_runtime.cpp" "$ROOT/chromo/runtime/ark_runtime.cpp" \
  -o "$TMP/test_ark_runtime"
"$TMP/test_ark_runtime"
printf '%s\n' '[M7.1] Checking version'
"$CH" --version | grep -q '0.7.12-m7.12'
printf 'M7.1 architecture inspection: PASS\n'
printf 'M7.1 lifecycle/context demo: PASS\n'
printf 'M7.1 state/configuration invariants: PASS\n'
printf 'M7.1 execution boundary: PASS\n'
printf 'M7.1 final acceptance: PASS (host acceptance only)\n'
