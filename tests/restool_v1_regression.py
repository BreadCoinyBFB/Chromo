#!/usr/bin/env python3
"""Usage: restool_v1_regression.py <chromo> — synthetic Restool 6 index, good and truncated."""
import os, struct, subprocess, sys, tempfile, zipfile

def s(t): b = t.encode() + b'\0'; return struct.pack('<H', len(b)) + b
def index(value):
    head = b'Restool 6.0.0.001'.ljust(128, b'\0')
    rid = 0x01000000
    ids = 136 + 12
    rec_off = ids + 16
    body = struct.pack('<II', 9, rid) + s(value) + s('app_name')
    data = (b'KEYS' + struct.pack('<II', ids, 0) + b'IDSS' + struct.pack('<III', 1, rid, rec_off)
            + struct.pack('<I', len(body)) + body)
    return head + struct.pack('<II', 136 + len(data), 1) + data

def run(chromo, blob):
    with tempfile.TemporaryDirectory() as d:
        hap = os.path.join(d, 't.hap')
        with zipfile.ZipFile(hap, 'w') as z:
            z.writestr('module.json', '{"app":{"bundleName":"a.b"},"module":{"name":"entry","type":"entry"}}')
            z.writestr('resources.index', blob)
        p = subprocess.run([chromo, 'resolve', hap, '0x01000000'], capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr

chromo = os.path.abspath(sys.argv[1])
rc, out = run(chromo, index('Hello'))
assert rc == 0 and 'Hello' in out, (rc, out)
rc, out = run(chromo, index('Hello')[:-5])
assert rc != 0, (rc, out)
print('PASS restool-v1-regression')
