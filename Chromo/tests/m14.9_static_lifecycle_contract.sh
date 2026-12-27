#!/usr/bin/env bash
# Confirms the real Calc_Demo MainAbility lifecycle methods' access flags and
# register/argument metadata. This is a static ABI audit, not invocation.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${1:-${CHROMO_BIN:-$ROOT/build/chromo}}"
ABC="${CHROMO_ABC_FIXTURE:-$ROOT/modules.abc}"
CLASS='Lohos.samples.distributedcalc/entry/ets/MainAbility/MainAbility;'
[[ -x "$CH" && -f "$ABC" ]] || { echo 'missing Chromo executable or API-12 ABC fixture' >&2; exit 2; }
OUT=$("$CH" abc ability-plan "$ABC" "$CLASS")
check_method() {
  local name="$1" args="$2"
  local block
  block=$(awk -v name="$name" '
    $0 == "  " name { found=1; print; next }
    found && /^  [^ ]/ { exit }
    found { print }
  ' <<<"$OUT")
  [[ -n "$block" ]] || { echo "missing method block: $name" >&2; exit 1; }
  grep -Fq 'access flags      : 0x00000008' <<<"$block" || { echo "$name is not ACC_STATIC" >&2; exit 1; }
  grep -Fq 'method kind       : STATIC' <<<"$block"
  grep -Fq 'receiver required : NO (static method)' <<<"$block"
  grep -Fq "num_args          : $args" <<<"$block"
}
check_method onCreate 5
check_method onDestroy 3
check_method onBackground 3
check_method onForeground 3
check_method onWindowStageCreate 4
check_method onWindowStageDestroy 3
grep -Fq 'Lifecycle methods    : 6 / 6' <<<"$OUT"
grep -Fq 'Invocation           : NOT PERFORMED' <<<"$OUT"
echo '[M14.9] six MainAbility lifecycle methods are ACC_STATIC: PASS'
echo '[M14.9] lifecycle argument-register metadata matches fixture: PASS'
echo '[M14.9] runtime invocation remains unperformed: PASS'
