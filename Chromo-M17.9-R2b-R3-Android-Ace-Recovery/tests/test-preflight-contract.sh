#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
python3 -m py_compile "$ROOT/scripts/m17.9-r2b-r3-preflight.py"
python3 "$ROOT/scripts/m17.9-r2b-r3-preflight.py" --root "$ROOT" --out build-contract >/dev/null || rc=$?
[ "${rc:-0}" -eq 2 ] || { echo "Expected fail-closed status 2 without pinned source/build prerequisites" >&2; exit 1; }
grep -q '"status": "BLOCKED"' "$ROOT/build-contract/M17.9-R2b-R3-PREFLIGHT.json"
echo 'M17.9 R2b/R3 PREFLIGHT CONTRACT OK'
