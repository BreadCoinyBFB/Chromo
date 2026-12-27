#!/usr/bin/env bash
# M8.2 unary opcode acceptance; bundled with M8.3 final package.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.2_acceptance.sh /path/to/chromo}")"
"$CH" --version | grep -q '0.9.12-m9.12'
echo '[M8.2] Version identity: PASS (full regression is run by the release build script)'
"$CH" runtime vm opcode-demo | grep -q 'M8.1 opcode execution    : PASS'
echo '[M8.2] M8.1 object opcode regression: PASS'
out=$("$CH" runtime vm unary-demo); printf '%s\n' "$out"
grep -q 'M8.2 unary opcode execution : PASS' <<<"$out"
# Exercise decoder recognition for neg/not/inc/dec using a bounded synthetic ABC window.
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
python3 - "$TMP/unary.abc" <<'PY'
import sys
p=sys.argv[1]
open(p,'wb').write(bytes(60)+bytes([0x1f,0,0x20,0,0x21,0,0x22,0,0x64]))
PY
out=$("$CH" abc decode "$TMP/unary.abc" 60 9); printf '%s\n' "$out"
for op in neg not inc dec; do grep -q "$op" <<<"$out"; done
echo '[M8.2] Decoder and unary execution acceptance: PASS'
