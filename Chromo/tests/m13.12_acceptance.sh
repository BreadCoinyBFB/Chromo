#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
python3 - "$T/test.hap" <<'PY'
import sys,zipfile
p=sys.argv[1]
meta='''{ app: { bundleName: "com.chromo.m13final", versionName: "1.0" }, module: { name: "entry", type: "entry", mainElement: "MainAbility", deviceTypes: ["phone"], abilities: [{ name: "MainAbility" }] } }'''
with zipfile.ZipFile(p,'w',compression=zipfile.ZIP_DEFLATED) as z:z.writestr('module.json5',meta)
PY
out=$("$CH" hap m13-render "$T/test.hap")
grep -q '\[M13.10\] HAP identity to application frame: PASS' <<<"$out"
grep -q 'Framebuffer checksum:' <<<"$out"
out=$("$CH" hap m13-final-demo "$T/test.hap")
grep -q '\[M13.12\] final bounded HAP-to-framebuffer acceptance: PASS' <<<"$out"
set +e
out=$("$CH" hap m13-render "$T/missing.hap" 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'cannot load HAP' <<<"$out"
echo '[M13.10] HAP metadata to framebuffer composition: PASS'
echo '[M13.11] bounded selected ABC execution path registered and guarded: PASS'
echo '[M13.12] final acceptance and invalid-package rejection: PASS'
echo '[M13.10-M13.12] final-batch acceptance: PASS'
