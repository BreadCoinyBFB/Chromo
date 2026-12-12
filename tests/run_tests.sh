#!/usr/bin/env bash
# Usage: tests/run_tests.sh /path/to/chromo
# Tests the CLI against synthetic fixtures. The "stand-in VM" tests exercise ONLY the
# process bridge (spawn/capture/exit-status); they are NOT evidence that Ark works.
set -u
CH=$(realpath "${1:?path to chromo}"); T=$(mktemp -d); pass=0; fail=0
chk() { # name expected_exit cmd...
  local n=$1 want=$2; shift 2; out=$("$@" 2>&1); got=$?
  if [ "$got" = "$want" ]; then pass=$((pass+1)); echo "PASS $n"; else fail=$((fail+1)); echo "FAIL $n (exit $got, want $want)"; echo "$out"; fi
}
has() { # name pattern cmd...
  local n=$1 p=$2; shift 2; if "$@" 2>&1 | grep -q -- "$p"; then pass=$((pass+1)); echo "PASS $n"; else fail=$((fail+1)); echo "FAIL $n"; fi
}
cd "$T"; mkdir -p h/ets h/libs/arm64-v8a h/resources/base
cat > h/module.json5 <<'J'
{ // comment
  "app": { "bundleName": "com.t.x", "versionName": "1.0" },
  "module": { "name": "entry", "type": "entry", "mainElement": "A", "deviceTypes": ["phone"],
    "abilities": [ { "name": "A", }, ], },
}
J
echo x > h/ets/modules.abc; echo x > h/resources.index; echo x > h/resources/base/a.json
(cd h && zip -q -r ../ok.hap .)
printf 'PANDA\0\0\0\xef\xbe\xad\xde\x0c\0\x06\0\x18\0\0\0\0\0\0\0' > ok.abc      # 24 bytes
printf 'PANDA\0\0\0\xef\xbe\xad\xde\x0c\0\x06\0\x18\0\0\0' > trunc.abc          # 20 bytes, header says 24
echo junk-not-abc-file-at-all > junk.abc; echo "not zip" > bad.hap
chk version 0 "$CH" --version
chk inspect-ok 0 "$CH" inspect ok.hap
has inspect-stage "App model    : stage" "$CH" inspect ok.hap
has inspect-abc "ets/modules.abc" "$CH" inspect ok.hap
has inspect-json5 "com.t.x" "$CH" inspect ok.hap
chk inspect-badzip 1 "$CH" inspect bad.hap
chk inspect-missing 1 "$CH" inspect nope.hap
chk abc-junk 1 "$CH" run-bytecode junk.abc
chk abc-trunc 1 "$CH" run-bytecode trunc.abc
chk no-runtime 4 env -u CHROMO_ARK_VM PATH=/nonexistent "$CH" run-bytecode ok.abc
[ "$(uname -m)" != aarch64 ] && chk wrong-arch-vm 4 env CHROMO_ARK_VM=/bin/true "$CH" run-bytecode ok.abc  # only meaningful on non-aarch64 hosts
chk vnc-unimpl 2 "$CH" vnc start
# process-bridge tests: /bin/echo and /bin/false stand in for the VM (NOT Ark!)
chk bridge-exit0 0 env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/echo "$CH" run-bytecode ok.abc
has bridge-stdout "ok.abc" env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/echo "$CH" run-bytecode ok.abc
chk bridge-exit1 6 env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/false "$CH" run-bytecode ok.abc
echo "passed=$pass failed=$fail"; rm -rf "$T"; [ $fail = 0 ]
