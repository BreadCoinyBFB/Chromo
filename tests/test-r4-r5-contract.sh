#!/data/data/com.termux/files/usr/bin/bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/third_party/arkui_ace_engine"
printf 'not a real checkout\n' > "$tmp/third_party/arkui_ace_engine/BUILD.gn"
set +e
python3 "$ROOT/scripts/m17.9-r4-ace-source-audit.py" --root "$tmp" >/dev/null 2>&1
rc=$?
set -e
[ "$rc" -eq 2 ] || { echo "R4 must fail closed on wrong pin (rc=$rc)"; exit 1; }
echo 'M17.9 R4/R5 fail-closed contract: PASS'
