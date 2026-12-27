#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
python3 - "$T/audit.hap" <<'PY'
import sys,zipfile
meta='''{ app: { bundleName: "com.chromo.audit", versionName: "0.1" }, module: { name: "entry", type: "entry", mainElement: "MainAbility", abilities: [{ name: "MainAbility" }] } }'''
with zipfile.ZipFile(sys.argv[1], 'w', compression=zipfile.ZIP_DEFLATED) as z:
    z.writestr('module.json5', meta)
    z.writestr('ets/modules.abc', b'not-an-abc')
PY
set +e
out=$("$CH" hap m14-audit "$T/audit.hap" 2>&1)
rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'M14.7 ABC Compatibility Audit' <<<"$out"
grep -q '\[REJECT\] ets/modules.abc' <<<"$out"
echo '[M14 diagnostic] malformed embedded ABC rejected safely by compatibility audit: PASS'
echo 'NOTE: this is a diagnostic regression only; it does not satisfy the corrected M14.7–M14.9 VNC execution gates.'
"$(cd "$(dirname "$0")" && pwd)/m14.7_decoder_operand_regression.sh" "$CH"
