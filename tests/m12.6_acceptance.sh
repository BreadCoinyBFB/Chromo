#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
OUT=$("$CH" arkui m12-layout-demo)
printf '%s\n' "$OUT"
for marker in '[M12.4] component sizing and positioning: PASS' '[M12.5] bounded layout constraints: PASS' '[M12.6] retained render-command generation: PASS' '[Safety] invalid dimensions and stale layout rejection: PASS' 'Result: PASS'; do grep -Fq "$marker" <<<"$OUT"; done
"$(dirname "$0")/m12.3_acceptance.sh" "$CH"
"$(dirname "$0")/m11.12_acceptance.sh" "$CH"
echo '[M12.4-M12.6] Second-batch acceptance: PASS'
