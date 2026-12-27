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
out=$("$CH" hap m13-state "$T/context.hap")
grep -q '\[M13.7\].*PASS' <<<"$out"
grep -q 'Render commands: 2' <<<"$out"
out=$("$CH" hap m13-api "$T/context.hap")
grep -q '\[M13.8\].*PASS' <<<"$out"
grep -q 'Result value: 1' <<<"$out"
set +e
out=$("$CH" hap m13-lifecycle "$T/context.hap" missing.abc Example main 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'ABC member not found' <<<"$out"
set +e
out=$("$CH" hap m13-state "$T/missing.hap" 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'cannot load HAP' <<<"$out"
echo '[M13.7] HAP identity and ArkUI application-state integration: PASS'
echo '[M13.8] bounded API resolution and native adapter invocation: PASS'
echo '[M13.9] Ability lifecycle method-entry preflight and safe rejection: PASS'
echo '[M13.7-M13.9] third-batch acceptance: PASS'
