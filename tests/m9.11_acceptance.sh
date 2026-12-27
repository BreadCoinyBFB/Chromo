#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
python3 - "$T/members.abc" <<'PY'
import struct,sys
path=sys.argv[1]
def uleb(v):
 out=bytearray()
 while True:
  b=v&0x7f; v >>= 7
  if v: out.append(b|0x80)
  else: out.append(b); return bytes(out)
cls=b'Ldemo/Main;'; field=b'count'; method=b'compute'
class_prefix=bytes([(len(cls)<<1)|1])+cls+b'\0'+struct.pack('<I',0)+uleb(1)+uleb(1)+uleb(1)+b'\0'
member_start=64+len(class_prefix); strings_off=member_start+20
field_rec=struct.pack('<HHI',0,5,strings_off)+uleb(8)+b'\0'
method_rec=struct.pack('<HHI',0,0,strings_off+len(field)+2)+uleb(9)+b'\0'
strings=bytes([(len(field)<<1)|1])+field+b'\0'+bytes([(len(method)<<1)|1])+method+b'\0'
body=class_prefix+field_rec+method_rec+strings
size=60+4+len(body)
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,size,0,0,1,60,0,0,0,0,0,0)
open(path,'wb').write(h+struct.pack('<I',64)+body)
PY
OUT=$("$CH" runtime vm abc-class-demo "$T/members.abc")
printf '%s\n' "$OUT"
grep -q '\[M9.11\] ABC class metadata registration: PASS (classes=1 fields=1 methods=1)' <<<"$OUT"
echo '[M9.11] ABC metadata integration acceptance: PASS'
