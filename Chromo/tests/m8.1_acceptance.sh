#!/usr/bin/env bash
# Chromo M8.1 Opcode Expansion I acceptance.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.1_acceptance.sh /path/to/chromo}")"
[ -x "$CH" ]
"$CH" --version | grep -q '0.8.1-m8.1'
echo '[M8.1] Version identity: PASS'
"$ROOT/tests/run_tests.sh" "$CH" | tee /tmp/chromo-m8.1-regression.log
grep -q 'failed=0' /tmp/chromo-m8.1-regression.log
echo '[M8.1] Existing regression suite: PASS'
out=$("$CH" runtime vm opcode-demo)
printf '%s\n' "$out"
grep -q 'M8.1 opcode execution    : PASS' <<<"$out"
grep -q 'heap property roundtrip  : PASS' <<<"$out"
grep -q 'allocation exhaustion    : PASS' <<<"$out"
echo '[M8.1] Opcode expansion acceptance: PASS'
