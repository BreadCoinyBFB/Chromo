#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
for script in m11.3_acceptance.sh m11.6_acceptance.sh m11.9_acceptance.sh; do
  "$(dirname "$0")/$script" "$CH"
done
INTEGRATION=$("$CH" lifecycle m11-integration-demo)
printf '%s\n' "$INTEGRATION"
for marker in '[M11.10] API context, service authorization and lifecycle gating: PASS' '[M11.10] async lifecycle event queue and dispatch integration: PASS'; do
  grep -Fq "$marker" <<<"$INTEGRATION"
done
grep -q 'Permission denied by default: yes' <<<"$INTEGRATION"
grep -q 'Final Ability state        : STOPPED' <<<"$INTEGRATION"
if "$CH" lifecycle m11-hap-run /path/that/does/not/exist.hap >/dev/null 2>&1; then
  echo '[M11.11] nonexistent HAP was unexpectedly accepted' >&2; exit 1
fi
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir -p "$T/hap/ets/entryability"
cat > "$T/hap/module.json5" <<'JSON'
{
  app: { bundleName: 'com.chromo.m11.acceptance', versionName: '1.0' },
  module: { name: 'entry', type: 'entry', mainElement: 'MainAbility', compileMode: 'esmodule',
    abilities: [{ name: 'MainAbility', srcEntry: './ets/entryability/EntryAbility.ets' }] }
}
JSON
printf '// fixture source metadata only\n' > "$T/hap/ets/entryability/EntryAbility.ets"
(cd "$T/hap" && zip -qr "$T/fixture.hap" .)
HAP=$("$CH" lifecycle m11-hap-run "$T/fixture.hap")
printf '%s\n' "$HAP"
for marker in '[M11.11] HAP metadata to application context: PASS' '[M11.11] main Ability declaration and initialization: PASS' '[M11.11] startup, foreground, background and shutdown: PASS'; do
  grep -Fq "$marker" <<<"$HAP"
done
grep -q 'Final Ability state: STOPPED' <<<"$HAP"
grep -q 'Application state  : DESTROYED' <<<"$HAP"
echo '[M11.10-M11.12] Final lifecycle acceptance: PASS'
