#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
OUT=$("$CH" arkui m12-final-demo)
printf '%s\n' "$OUT"
for marker in '[M12.10] integrated component/layout/state/event/render runtime: PASS' '[M12.11] ABC method-metadata to component binding catalog: PASS' '[M12.12] final integration and bounded rejection checks: PASS' '[Safety] invalid node and duplicate binding rejection: PASS' 'Result: PASS'; do grep -Fq "$marker" <<<"$OUT"; done
"$(dirname "$0")/m12.9_acceptance.sh" "$CH"
echo '[M12.10-M12.12] Final-batch acceptance: PASS'
