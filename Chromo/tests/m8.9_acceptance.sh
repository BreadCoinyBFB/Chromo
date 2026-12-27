#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.9_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.8_acceptance.sh" "$CH"
out=$("$CH" runtime vm compatibility-demo); printf '%s\n' "$out"
grep -q 'M8.9 runtime compatibility profile     : PASS' <<<"$out"
grep -q '0.9.12-m9.12' < <("$CH" --version)
"$ROOT/tests/m8.7_acceptance.sh" "$CH"
echo '[M8.8-M8.9] Combined M8.1-M8.9 acceptance: PASS'
