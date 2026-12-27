#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.14.7-m14.7'
T=$(mktemp -d); PORT=15932; PID=''
cleanup(){ [[ -z "$PID" ]] || kill "$PID" 2>/dev/null || true; rm -rf "$T"; }
trap cleanup EXIT
python3 - "$T/test.hap" <<'PY'
import sys,zipfile,struct
meta='''{ app: { bundleName: "com.chromo.m14beta", versionName: "0.1" }, module: { name: "entry", type: "entry", mainElement: "MainAbility", abilities: [{ name: "MainAbility" }] } }'''
idx=bytearray(b'RestoolV2 6.1.0.003'.ljust(128,b'\0'))
idx+=struct.pack('<III',271,2,217)
idx+=b'KEYS'+struct.pack('<II',1,1)+struct.pack('<II',6,0)
idx+=b'KEYS'+struct.pack('<II',0,0)
idx+=b'IDSS'+struct.pack('<III',45,1,1)
idx+=struct.pack('<III',9,29,1)+bytes.fromhex('01 00 00 01 01 01 00 00 05 00 00 00')+b'title'
idx+=b'DATA'+struct.pack('<II',40,1)
idx+=bytes.fromhex('01 00 00 01 1c 00 00 00 02 00 00 00')
idx+=bytes.fromhex('00 00 00 00 01 01 00 00')
idx+=bytes.fromhex('01 00 00 00 08 01 00 00')
idx+=b'\x05\x00hello\x05\x00world'
assert len(idx)==271
with zipfile.ZipFile(sys.argv[1],'w',compression=zipfile.ZIP_DEFLATED) as z:
 z.writestr('module.json5',meta)
 z.writestr('resources.index',idx)
PY
"$CH" vnc serve-hap "$T/test.hap" "$PORT" >"$T/server.log" 2>&1 & PID=$!
python3 - "$PORT" <<'PY'
import socket,sys,time
s=None; port=int(sys.argv[1])
for _ in range(50):
 try:s=socket.create_connection(('127.0.0.1',port),timeout=.5);break
 except OSError:time.sleep(.1)
assert s, 'HAP VNC server did not listen'
s.settimeout(4)
def exact(n):
 out=b''
 while len(out)<n:
  part=s.recv(n-len(out)); assert part,'unexpected VNC disconnect'; out+=part
 return out
assert exact(12)==b'RFB 003.008\n'
s.sendall(b'RFB 003.008\n'); assert exact(2)==bytes([1,1])
s.sendall(b'\x01'); assert exact(4)==b'\0\0\0\0'
s.sendall(b'\x01')
server=exact(24); w=int.from_bytes(server[:2],'big'); h=int.from_bytes(server[2:4],'big'); n=int.from_bytes(server[20:24],'big')
name=exact(n); assert (w,h)==(640,360) and b'Chromo M5 VNC' in name
# Full 640x360 framebuffer render.
s.sendall(b'\x03\x00'+bytes(4)+bytes.fromhex('02 80 01 68'))
update=exact(16); assert update[:4]==b'\x00\x00\x00\x01'
assert int.from_bytes(update[8:10],'big')==640 and int.from_bytes(update[10:12],'big')==360
exact(640*360*4)
# Pointer press/release over the preview button; each dispatch pumps a frame.
s.sendall(b'\x05\x01'+bytes.fromhex('00 8c 00 f7'))
s.sendall(b'\x05\x00'+bytes.fromhex('00 8c 00 f7'))
s.sendall(b'\x03\x00'+bytes(4)+bytes.fromhex('02 80 01 68'))
assert exact(16)[:4]==b'\x00\x00\x00\x01'; exact(640*360*4)
s.close()
PY
kill "$PID" 2>/dev/null || true; wait "$PID" 2>/dev/null || true; PID=''
grep -q 'M14.1 HAP package preflight: PASS' "$T/server.log"
grep -q 'M14.2 HAP metadata UI session: PASS' "$T/server.log"
grep -q 'M14.4 HAP resource component model: PASS (components=9, indexed-strings=1)' "$T/server.log"
grep -q 'M14.5 framebuffer component rendering: ready' "$T/server.log"
grep -q 'M14.6 live VNC synchronization: input/frame-request refresh enabled' "$T/server.log"
grep -q 'Scope: bounded resource-string preview; no original ArkUI tree reconstruction' "$T/server.log"
grep -q 'pointer-events=2' "$T/server.log"
echo '[M14.4] default-qualified HAP string resources -> bounded component model: PASS'
echo '[M14.5] component tree -> 640x360 framebuffer -> complete RFB payload: PASS'
echo '[M14.6] pointer press/release -> frame pump -> synchronized VNC update: PASS'
echo '[M14.1-M14.6] HAP VNC session integration: PASS'
