#!/usr/bin/env bash
# Chromo M7.2 ABC code-item discovery acceptance.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m7.2_acceptance.sh /path/to/chromo}")"
[ -x "$CH" ] || { echo "error: binary is not executable: $CH" >&2; exit 2; }
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

printf '%s\n' '[M7.2] Running complete regression suite'
"$ROOT/tests/run_tests.sh" "$CH"
printf '%s\n' '[M7.2] Building synthetic ArkTS v12 ABC with one method Code item'
python3 - "$TMP/valid.abc" "$TMP/bad.abc" <<'PY'
import struct, sys
b=bytearray(240)
def u32(o,v): struct.pack_into('<I',b,o,v)
def u16(o,v): struct.pack_into('<H',b,o,v)
b[0:8]=b'PANDA\0\0\0'
b[12:16]=bytes([12,0,6,0]); u32(16,len(b))
u32(28,1); u32(32,60)       # one global class index
u32(52,1); u32(56,64)       # one 40-byte index region
u32(60,128)                 # global class entity offset
u32(64,128); u32(68,240)    # region bounds
u32(72,1); u32(76,104)      # class region index
u32(80,0); u32(84,0)        # combined method/string/literal index empty
u32(104,128)                # class region index entry
# Class record at 128: LTest;, link, flags, 0 fields, 1 method, no class tags
b[128:130]=bytes([13,ord('L')])
b[130:135]=b'Test;'
b[135]=0
u32(136,0); b[140:143]=bytes([0,0,1]); b[143]=0
# Method record: owner=0, proto=0, name offset=180, access=0, CODE tag + offset=200, terminator
u16(144,0); u16(146,0); u32(148,180); b[152]=0
b[153]=1; u32(154,200); b[158]=0
# Method name string: "main"
b[180:186]=bytes([9])+b'main\0'
# Code item: num_vregs=2, num_args=1, code_size=3, tries_size=0; bytes are opaque to M7.2
b[200:207]=bytes([2,1,3,0,0x01,0x02,0x03])
open(sys.argv[1],'wb').write(b)
# Corrupt code_size so instruction span escapes declared region.
bad=bytearray(b); bad[202]=0x7f
open(sys.argv[2],'wb').write(bad)
PY
"$CH" abc code-items "$TMP/valid.abc" >"$TMP/report.txt"
grep -q 'Chromo ABC Code Item Discovery (M7.2)' "$TMP/report.txt"
grep -q 'LTest;.main' "$TMP/report.txt"
grep -q 'num_vregs         : 2' "$TMP/report.txt"
grep -q 'num_args          : 1' "$TMP/report.txt"
grep -q 'code_size         : 3 bytes' "$TMP/report.txt"
grep -q 'Instruction decoding : NOT IMPLEMENTED (M7.3)' "$TMP/report.txt"
if "$CH" abc code-items "$TMP/bad.abc" >"$TMP/bad.out" 2>"$TMP/bad.err"; then
  echo 'error: malformed Code item unexpectedly accepted' >&2; exit 1
fi
grep -q 'instruction byte range exceeds' "$TMP/bad.err"
"$CH" --version | grep -q '0.7.12-m7.12'
printf 'M7.2 method CODE-tag discovery: PASS\n'
printf 'M7.2 Code header extraction: PASS\n'
printf 'M7.2 instruction-span bounds: PASS\n'
printf 'M7.2 malformed Code rejection: PASS\n'
printf 'M7.2 instruction decoding boundary: PASS\n'
printf 'M7.2 final acceptance: PASS (host acceptance only)\n'
