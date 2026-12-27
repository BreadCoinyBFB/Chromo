#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.8_acceptance.sh /path/to/chromo}")"
out=$("$CH" runtime vm exception-demo); printf '%s\n' "$out"
grep -q 'M8.8 exception foundations            : PASS' <<<"$out"
echo '[M8.8] exception foundations acceptance: PASS'
