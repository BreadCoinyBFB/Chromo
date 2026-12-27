#!/usr/bin/env bash
# Regression for Ark API-12 operand layouts and one encountered prefixed opcode.
set -euo pipefail
CH="$(realpath "${1:?usage: tests/m14.7_decoder_operand_regression.sh /path/to/chromo}")"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
python3 - "$TMP/valid.abc" "$TMP/badreg.abc" <<'PY'
import struct,sys
def make(path, code):
    b=bytearray(60+len(code)); b[:8]=b'PANDA\0\0\0'; b[12:16]=bytes([12,0,6,0]); struct.pack_into('<I',b,16,len(b)); b[60:]=code; open(path,'wb').write(b)
# Binary ops use accumulator + IC + v; callthisN carries receiver + N args.
# FB 14 imm8 is callruntime.isfalse in the API-12 ISA.
make(sys.argv[1], bytes([0x0a,2,3, 0x2d,7,4, 0x2e,8,4,5, 0xfb,0x14,9, 0x05,1, 0x27,2,3, 0x33,1,0x34,0x12,2, 0xae, 0x64]))
make(sys.argv[2], bytes([0x0a,2,9, 0x64]))
PY
"$CH" abc decode "$TMP/valid.abc" 60 25 >"$TMP/decode.out"
grep -q 'add2 .*ic=2, v3' "$TMP/decode.out"
grep -q 'callthis0 .*ic=7, v4' "$TMP/decode.out"
grep -q 'callthis1 .*ic=8, v4, v5' "$TMP/decode.out"
grep -q 'callruntime.isfalse .*ic=9' "$TMP/decode.out"
grep -q 'createemptyarray .*ic=1' "$TMP/decode.out"
grep -q 'strictnoteq .*ic=2, v3' "$TMP/decode.out"
grep -q 'definefunc .*ic=1, method=4660, argc=2' "$TMP/decode.out"
grep -q 'asyncfunctionenter' "$TMP/decode.out"
"$CH" abc validate "$TMP/valid.abc" 60 25 6 >"$TMP/valid.out"
grep -q 'Register bounds      : PASS' "$TMP/valid.out"
if "$CH" abc validate "$TMP/badreg.abc" 60 4 5 >"$TMP/bad.out" 2>"$TMP/bad.err"; then
  echo 'error: out-of-range binary operand accepted' >&2; exit 1
fi
grep -q 'register v9 .*register limit (num_vregs=5, num_args=0)' "$TMP/bad.err"
echo 'M14.7 accumulator/IC/register binary operand layout: PASS'
echo 'M14.7 callthis receiver/argument widths: PASS'
echo 'M14.7 callruntime prefix operand width: PASS'
echo 'M14.7 additional API-12 instruction formats: PASS'
echo 'M14.7 operand register-bound validation: PASS'
