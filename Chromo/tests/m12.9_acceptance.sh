#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
OUT=$("$CH" arkui m12-interaction-demo)
printf '%s\n' "$OUT"
for marker in '[M12.7] bounded pointer/keyboard event queue and dispatch: PASS' '[M12.8] component state storage, revisions and value limits: PASS' '[M12.9] pointer activation, focus and keyboard interaction: PASS' '[Safety] event queue overflow and oversized state rejection: PASS' 'Result: PASS'; do grep -Fq "$marker" <<<"$OUT"; done
"$(dirname "$0")/m12.6_acceptance.sh" "$CH"
echo '[M12.7-M12.9] Third-batch acceptance: PASS'
