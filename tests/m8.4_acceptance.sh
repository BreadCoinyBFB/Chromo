#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.4_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.3_acceptance.sh" "$CH"
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
python3 - "$TMP/branches.abc" <<'PY'
import sys
# jmp8, jmp16, jmp32, jeqz8, jnez16, jeqz32
code=bytes([0x4d,0, 0x4e,0,0, 0x98,0,0,0,0, 0x4f,0, 0x9b,0,0, 0x9a,0,0,0,0])
open(sys.argv[1],'wb').write(bytes(60)+code)
PY
out=$("$CH" abc decode "$TMP/branches.abc" 60 20); printf '%s\n' "$out"
for op in jmp jeqz jnez; do grep -q "$op" <<<"$out"; done
echo '[M8.4] 8/16/32-bit branch decoder acceptance: PASS'
out=$("$CH" runtime vm branch-demo); printf '%s\n' "$out"
grep -q 'M8.4 branch engine expansion        : PASS' <<<"$out"
echo '[M8.4] Branch execution acceptance: PASS'
echo '[M8.4] Combined M8.1-M8.4 regression acceptance: PASS'
