#!/usr/bin/env bash
# Chromo M5 final release gate. Usage: tests/m5_acceptance.sh /path/to/chromo
set -euo pipefail
CH=$(realpath "${1:?usage: tests/m5_acceptance.sh /path/to/chromo}")
ROOT=$(cd "$(dirname "$0")/.." && pwd)
command -v python3 >/dev/null 2>&1 || { echo "FAIL python3 is required for the VNC protocol suite" >&2; exit 2; }

printf '%s\n' '=== Chromo M5.5 final acceptance ==='
printf '%s\n' '[1/4] VNC capability inspection'
VERSION=$("$CH" --version)
if ! grep -Eq '0\.5\.5-m5\.5\.2|0\.6\.1-m6\.1|0\.6\.2-m6\.2' <<<"$VERSION"; then
  echo "FAIL stale or incorrect Chromo binary: $VERSION" >&2
  echo 'This executable is not an M5.5.2-or-newer compatible build. Rebuild Chromo and use the matching build/chromo.' >&2
  exit 1
fi
INSPECT=$("$CH" vnc inspect)
for token in 'RFB 3.8' 'loopback' 'incremental dirty-region updates' 'keyboard and pointer dispatch' 'one active client'; do
  if ! grep -Fqi -- "$token" <<<"$INSPECT"; then
    echo "FAIL missing VNC capability: $token" >&2
    echo "--- actual vnc inspect output ---" >&2
    printf '%s\n' "$INSPECT" >&2
    exit 1
  fi
done
echo 'PASS VNC capability and security-boundary inspection'

printf '%s\n' '[2/4] RFB protocol and end-to-end lifecycle tests'
python3 "$ROOT/tests/test_vnc_handshake.py" "$CH"
echo 'PASS RFB protocol and lifecycle suite'

printf '%s\n' '[3/4] Full Chromo regression suite'
bash "$ROOT/tests/run_tests.sh" "$CH"
echo 'PASS full Chromo regression suite'

printf '%s\n' '[4/4] Final scope and release checks'
if grep -Eqi '0\.0\.0\.0|INADDR_ANY' "$ROOT/chromo/runtime/vnc.cpp"; then
  echo 'FAIL VNC listener must remain loopback-only' >&2
  exit 1
fi
echo 'PASS loopback-only and documented capability boundaries'
printf '%s\n' 'M5.5 HOST ACCEPTANCE: PASS'
printf '%s\n' 'Note: real VNC viewer testing on the target device remains a separate device acceptance check.'
