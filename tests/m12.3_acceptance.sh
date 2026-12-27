#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
OUT=$("$CH" arkui m12-demo)
printf '%s\n' "$OUT"
for marker in '[M12.1] architecture profile and bounded model: PASS' '[M12.2] built-in component registry and duplicate rejection: PASS' '[M12.3] parent-child tree, lookup, depth and subtree removal: PASS' '[Safety] invalid component/parent rejection and tree invariants: PASS' 'Result: PASS'; do grep -Fq "$marker" <<<"$OUT"; done
"$CH" arkui m12-inspect | grep -q 'Column, Row, Text, Button, Image, TextInput'
"$(dirname "$0")/m11.12_acceptance.sh" "$CH"
echo '[M12.1-M12.3] First-batch acceptance: PASS'
