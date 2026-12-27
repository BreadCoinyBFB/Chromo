#!/data/data/com.termux/files/usr/bin/bash
set -eu
cd "${HOME}/Chromo"
REPORT="build-m17.9-r5/M17.9-R5-EVIDENCE-GATE.md"
OUT="build-m17.9-r5/M17.9-R5-BLOCKER-DIAGNOSTIC.txt"
if [ ! -f "$REPORT" ]; then
  echo "R5_REPORT_MISSING=$REPORT" | tee "$OUT"
  exit 2
fi
python3 - "$REPORT" "$OUT" <<'PY'
from pathlib import Path
import re, sys
src, dst = map(Path, sys.argv[1:])
text = src.read_text(errors='replace')
lines = text.splitlines()
# Keep exact report lines that identify failed or blocked checks; exclude general narrative.
patterns = re.compile(r'\b(BLOCK|BLOCKED|FAIL|FAILED|MISSING|NOT FOUND|NOT GENERATED|REQUIRED|UNRESOLVED|NO)\b', re.I)
hits = []
for i, line in enumerate(lines, 1):
    if patterns.search(line):
        clean = line.strip()
        if clean and clean not in hits:
            hits.append(f'{i}: {clean}')
summary = [
    'M17.9 R5 — EXACT BLOCKER DIAGNOSTIC',
    f'Source report: {src}',
    f'Report lines: {len(lines)}',
    f'Matching lines: {len(hits)}',
    '',
]
summary += hits or ['No blocker keywords found; inspect the full report.']
dst.parent.mkdir(parents=True, exist_ok=True)
dst.write_text('\n'.join(summary) + '\n')
print('R5 DIAGNOSTIC COMPLETE')
print('BLOCKER_LINES=', len(hits))
print('DIAGNOSTIC_REPORT=', dst)
for item in hits:
    print(item)
PY
