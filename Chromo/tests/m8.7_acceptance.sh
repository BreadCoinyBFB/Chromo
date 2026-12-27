#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.7_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.6_acceptance.sh" "$CH"
out=$("$CH" runtime vm abi-demo); printf '%s\n' "$out"
grep -q 'M8.7 bounded argument/return ABI     : PASS' <<<"$out"
echo '[M8.7] tagged argument/return ABI acceptance: PASS'
"$ROOT/tests/m8.5_acceptance.sh" "$CH"
echo '[M8.6-M8.7] Combined M8.1-M8.7 acceptance: PASS'
