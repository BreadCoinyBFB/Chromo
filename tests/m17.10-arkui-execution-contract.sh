#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
python3 -m py_compile "$ROOT/scripts/m17.10-arkui-execution.py"
python3 "$ROOT/scripts/m17.10-arkui-execution.py" --help >/dev/null
grep -q 'discover_manifest' "$ROOT/scripts/m17.10-arkui-execution.py"
grep -q 'pinned_revision_evidence' "$ROOT/scripts/m17.10-arkui-execution.py"
grep -q 'does not claim ArkUI execution' "$ROOT/scripts/m17.10-arkui-execution.py"
echo 'M17.10-ARKUI-EXECUTION-CONTRACT-OK (automatic M17.9 path recovery; execution still requires live Ace/Ark binding)'
