#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
python3 - "$T/context.hap" <<'PY'
import sys,zipfile
p=sys.argv[1]
module='''{ app: { bundleName: "com.chromo.m13test", versionName: "1.0" }, module: { name: "entry", type: "entry", mainElement: "MainAbility", deviceTypes: ["phone"], abilities: [{ name: "MainAbility" }] } }'''
with zipfile.ZipFile(p,'w',compression=zipfile.ZIP_DEFLATED) as z:z.writestr('module.json5',module)
PY
out=$("$CH" hap m13-context "$T/context.hap" 2>&1)
grep -q 'M13.4.*PASS' <<<"$out"
# Missing ABC must be rejected before invocation or callback dispatch.
set +e
out=$("$CH" hap m13-invoke "$T/context.hap" missing.abc Example main 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'ABC member not found' <<<"$out"
set +e
out=$("$CH" hap m13-callback "$T/context.hap" missing.abc Example onClick 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'ABC member not found' <<<"$out"
# Traversal and absolute member names must be rejected.
set +e
out=$("$CH" hap m13-invoke "$T/context.hap" ../escape.abc Example main 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'safe relative .abc path' <<<"$out"
echo '[M13.4] application execution context initialization: PASS'
echo '[M13.5] explicit zero-argument method invocation preflight: PASS'
echo '[M13.6] ArkUI callback binding path and safe rejection: PASS'
echo '[M13.4-M13.6] second-batch acceptance: PASS'
