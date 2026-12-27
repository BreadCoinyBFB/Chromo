#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.14.7-m14.7'
T=$(mktemp -d); PORT=15931; PID=''
cleanup(){ [[ -z "$PID" ]] || kill "$PID" 2>/dev/null || true; rm -rf "$T"; }
trap cleanup EXIT
python3 - "$T/test.hap" <<'PY'
import sys,zipfile
meta='''{ app: { bundleName: "com.chromo.m14beta", versionName: "0.1" }, module: { name: "entry", type: "entry", mainElement: "MainAbility", abilities: [{ name: "MainAbility" }] } }'''
with zipfile.ZipFile(sys.argv[1],'w',compression=zipfile.ZIP_DEFLATED) as z:z.writestr('module.json5',meta)
PY
"$CH" vnc serve-hap "$T/test.hap" "$PORT" >"$T/server.log" 2>&1 & PID=$!
python3 - "$PORT" <<'PY'
import socket,sys,time
port=int(sys.argv[1]); s=None
for _ in range(50):
 try:s=socket.create_connection(('127.0.0.1',port),timeout=.5);break
 except OSError:time.sleep(.1)
assert s, 'VNC HAP server did not listen'
s.settimeout(2)
assert s.recv(12)==b'RFB 003.008\n'
s.sendall(b'RFB 003.008\n')
assert s.recv(2)==bytes([1,1])
s.sendall(b'\x01')
assert s.recv(4)==b'\0\0\0\0'
s.sendall(b'\x01')
head=b''
while len(head)<24: head+=s.recv(24-len(head))
w=int.from_bytes(head[0:2],'big');h=int.from_bytes(head[2:4],'big');n=int.from_bytes(head[20:24],'big')
name=b''
while len(name)<n:name+=s.recv(n-len(name))
assert (w,h)==(640,360)
assert b'Chromo M5 VNC' in name
s.close()
PY
kill "$PID" 2>/dev/null || true; wait "$PID" 2>/dev/null || true; PID=''
grep -q 'M14.1 HAP package preflight: PASS' "$T/server.log"
grep -q 'M14.2 HAP metadata UI session: PASS' "$T/server.log"
echo '[M14.1] HAP package preflight and session metadata: PASS'
echo '[M14.2] HAP metadata UI session composition: PASS'
echo '[M14.3] RFB 3.8 HAP-specific VNC handshake and framebuffer dimensions: PASS'
echo '[M14.1-M14.3] first-batch acceptance: PASS'
