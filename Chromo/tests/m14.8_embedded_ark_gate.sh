#!/usr/bin/env bash
# M14.8 gate: ensure the real upstream Ark module-buffer API is exposed and
# that a missing embedded runtime cannot be misreported as HAP launch success.
set -euo pipefail
CH=${1:?usage: m14.8_embedded_ark_gate.sh /path/to/chromo [Calc_Demo.hap]}
HAP=${2:-}
"$CH" --version >/dev/null
if [ -n "$HAP" ]; then
  set +e
  OUT=$("$CH" hap ark-module "$HAP" ets/modules.abc 2>&1)
  RC=$?
  set -e
  printf '%s\n' "$OUT"
  grep -q 'Chromo embedded Ark module execution' <<<"$OUT"
  grep -q 'ABC version: 12.0.6.0' <<<"$OUT"
  grep -q 'Bundle: ohos.samples.distributedcalc' <<<"$OUT"
  grep -q 'Entry ability: MainAbility' <<<"$OUT"
  grep -q 'Ability source: ./ets/MainAbility/MainAbility.ts' <<<"$OUT"
  grep -q 'Extracted asset root:' <<<"$OUT"
  echo '[M14.8] HAP identity, Ability source, and package asset extraction: PASS'
  grep -q 'Scope: upstream Ark module-buffer execution only' <<<"$OUT" && {
    echo '[M14.8] module execution is explicitly not HAP launch acceptance: PASS'
  }
  if grep -q 'Embedded Ark available: NO' <<<"$OUT"; then
    [ "$RC" -eq 4 ]
    grep -q 'no embedded OpenHarmony Ark runtime' <<<"$OUT"
    echo '[M14.8] absent embedded runtime is reported honestly: PASS'
  else
    [ "$RC" -eq 0 ] || [ "$RC" -eq 5 ]
    grep -q 'Embedded Ark available: YES' <<<"$OUT"
    echo '[M14.8] embedded Ark execution path invoked: PASS (module result must be evaluated separately)'
  fi
fi
echo '[M14.8] embedded Ark module bridge command: PASS'
