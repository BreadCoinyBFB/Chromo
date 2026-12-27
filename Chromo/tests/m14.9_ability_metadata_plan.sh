#!/usr/bin/env bash
# Static Ability metadata plan regression for the real API-12 Calc_Demo fixture.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${1:-${CHROMO_BIN:-$ROOT/build/chromo}}"
ABC="${CHROMO_ABC_FIXTURE:-$ROOT/modules.abc}"
CLASS='Lohos.samples.distributedcalc/entry/ets/MainAbility/MainAbility;'
[[ -x "$CH" && -f "$ABC" ]] || { echo 'missing Chromo executable or API-12 ABC fixture' >&2; exit 2; }
OUT=$("$CH" abc ability-plan "$ABC" "$CLASS")
for method in onCreate onDestroy onBackground onForeground onWindowStageCreate onWindowStageDestroy; do
  grep -Fq "  $method" <<<"$OUT" || { printf '%s\n' "$OUT" >&2; echo "missing lifecycle method: $method" >&2; exit 1; }
done
grep -Fq 'Lifecycle methods    : 6 / 6' <<<"$OUT"
grep -Fq 'Validated methods    : 9 / 9' <<<"$OUT"
grep -Fq 'Decoded instructions: 196' <<<"$OUT"
grep -Fq 'Bytecode validation  : PASS (all code-bearing class methods)' <<<"$OUT"
grep -Fq 'onCreate' <<<"$OUT"
grep -Fq 'num_vregs         : 4' <<<"$OUT"
grep -Fq 'num_args          : 5' <<<"$OUT"
grep -Fq 'Receiver resolution  : NOT PERFORMED' <<<"$OUT"
grep -Fq 'Argument construction: NOT PERFORMED' <<<"$OUT"
grep -Fq 'Invocation           : NOT PERFORMED' <<<"$OUT"
grep -Fq 'Metadata plan        : COMPLETE (static only)' <<<"$OUT"
set +e
BAD=$("$CH" abc ability-plan "$ABC" 'Lohos.samples.distributedcalc/entry/ets/MainAbility/DoesNotExist;' 2>&1)
RC=$?
set -e
[[ "$RC" -eq 2 ]]
grep -Fq 'class has no code-bearing methods' <<<"$BAD"
echo '[M14.9] real MainAbility lifecycle metadata plan: PASS (static only)'
echo '[M14.9] unknown class rejection: PASS'
