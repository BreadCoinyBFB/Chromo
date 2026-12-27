#!/usr/bin/env bash
set -euo pipefail
cd "$HOME/Chromo"
echo "[R4 REPAIR] Re-running complete source analysis..."
python3 scripts/m17.9-r4-complete-analysis.py --root "$PWD"
echo
for f in \
  build-m17.9-r4/M17.9-R4-COMPLETE-ANALYSIS.json \
  build-m17.9-r4/M17.9-R4-COMPLETE-ANALYSIS.md \
  build-m17.9-r4/M17.9-R4-ANDROID-PORT-ARCHITECTURE.md
do
  if [ ! -s "$f" ]; then
    echo "[R4 REPAIR] FAILED: expected report missing or empty: $f"
    exit 2
  fi
  echo "[R4 REPAIR] VERIFIED: $f"
done
echo "[R4 REPAIR] ALL THREE REPORTS VERIFIED"
echo "[R4 REPAIR] This is static analysis only; no Ace compilation performed."
