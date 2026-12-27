#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${1:-${CHROMO_BIN:-$ROOT/build/chromo}}"
ABC="${CHROMO_ABC_FIXTURE:-$ROOT/modules.abc}"
if [[ ! -x "$CH" || ! -f "$ABC" ]]; then
  echo "missing Chromo executable or API-12 ABC fixture" >&2
  exit 2
fi
# Code-item windows for the nine methods belonging to the fixture's declared
# MainAbility class. Offsets/sizes are pinned to this exact modules.abc sample.
windows=(
  "51675 139 constructor"
  "51818 35 func_main_0"
  "51359 110 onCreate"
  "51473 37 onDestroy"
  "51290 24 MainAbility_constructor"
  "51318 37 onBackground"
  "51514 37 onForeground"
  "51555 74 onWindowStageCreate"
  "51633 37 onWindowStageDestroy"
)
for item in "${windows[@]}"; do
  read -r offset length name <<<"$item"
  out="$("$CH" abc decode "$ABC" "$offset" "$length" 2>&1)" || {
    printf '%s\n' "$out" >&2
    echo "MainAbility code window failed: $name" >&2
    exit 1
  }
  grep -Fq 'Execution            : NOT PERFORMED' <<<"$out"
done
MEMBERS="$("$CH" abc members "$ABC")"
for method in onCreate onDestroy onBackground onForeground onWindowStageCreate onWindowStageDestroy; do
  grep -Fq "#$method" <<<"$MEMBERS" || {
    echo "MainAbility lifecycle method missing from ABC member inventory: $method" >&2
    exit 1
  }
done
echo '[M14.9] Calc_Demo MainAbility method inventory and all nine code windows decode: PASS'
echo '[M14.9] Scope: static bytecode decode only; no Ability lifecycle execution claimed'
# Exercise the method-aware validator with MainAbility.onCreate's actual ABC
# register metadata. The command must validate locals + argument registers, then
# stop rather than inventing a receiver/arguments for execution.
set +e
invoke_out="$($CH abc run-method "$ABC" 'Lohos.samples.distributedcalc/entry/ets/MainAbility/MainAbility;' '#~@0>#onCreate' 2>&1)"
invoke_rc=$?
set -e
[[ "$invoke_rc" -eq 2 ]] || { printf '%s\n' "$invoke_out" >&2; echo 'expected safe refusal after method bytecode validation' >&2; exit 1; }
grep -Fq 'method bytecode validated, but execution requires 5 real argument register(s)' <<<"$invoke_out"
echo '[M14.9] MainAbility.onCreate locals + argument-register validation: PASS'
echo '[M14.9] Invocation boundary: refused without fabricated receiver/arguments'
