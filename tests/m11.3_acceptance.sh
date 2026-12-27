#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
INSPECT=$("$CH" lifecycle m11-inspect)
printf '%s\n' "$INSPECT"
printf '%s\n' "$INSPECT" | grep -q 'chromo.application-lifecycle/1.0'
printf '%s\n' "$INSPECT" | grep -q '32 active applications'
OUT=$("$CH" lifecycle m11-demo)
printf '%s\n' "$OUT"
for milestone in M11.1 M11.2 M11.3; do
  printf '%s\n' "$OUT" | grep -q "\[$milestone\].*: PASS"
done
printf '%s\n' "$OUT" | grep -q 'limit enforced; destroyed slots reusable'
printf '%s\n' "$OUT" | grep -q 'no Ability code invoked'
printf '%s\n' "$OUT" | grep -q 'Result             : PASS'
if "$CH" lifecycle m11-hap /path/that/does/not/exist.hap >/dev/null 2>&1; then
  echo '[M11.2] nonexistent HAP path was unexpectedly accepted' >&2
  exit 1
fi
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/hap/ets/entryability"
cat > "$TMP/hap/module.json5" <<'JSON'
{
  app: { bundleName: 'com.chromo.lifecycle.test', versionName: '1.0' },
  module: {
    name: 'entry', type: 'entry', mainElement: 'MainAbility',
    compileMode: 'esmodule',
    abilities: [{ name: 'MainAbility', srcEntry: './ets/entryability/EntryAbility.ets' }]
  }
}
JSON
printf '// metadata fixture only\n' > "$TMP/hap/ets/entryability/EntryAbility.ets"
(cd "$TMP/hap" && zip -qr "$TMP/fixture.hap" .)
HAP_OUT=$("$CH" lifecycle m11-hap "$TMP/fixture.hap")
printf '%s\n' "$HAP_OUT"
printf '%s\n' "$HAP_OUT" | grep -q 'Bundle             : com.chromo.lifecycle.test'
printf '%s\n' "$HAP_OUT" | grep -q 'Main Ability       : MainAbility'
printf '%s\n' "$HAP_OUT" | grep -q 'Instance state     : CONTEXT_READY'
echo '[M11.2] Stage HAP metadata to lifecycle context integration: PASS'
echo '[M11.3] M11.1-M11.3 acceptance: PASS'
