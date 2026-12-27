#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.6_acceptance.sh /path/to/chromo}")"
out=$("$CH" runtime vm resolve-demo); printf '%s\n' "$out"
grep -q 'M8.6 bounded method resolution      : PASS' <<<"$out"
echo '[M8.6] method resolution acceptance: PASS'
