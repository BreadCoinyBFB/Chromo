#!/usr/bin/env bash
# End-to-end Ark checks (Termux, aarch64). Usage: tests/test-ark.sh   (needs build/chromo, build/ark_js_vm, build/pandasm)
# ASSERT lines fail the script; OBSERVE lines only print what happened (behaviour not yet established).
cd "$(dirname "$0")/.."; B=build; T=$(mktemp -d); pass=0; fail=0
for t in chromo ark_js_vm pandasm; do [ -x $B/$t ] || { echo "missing $B/$t"; exit 2; }; done
ok() { pass=$((pass+1)); echo "PASS $1"; }; bad() { fail=$((fail+1)); echo "FAIL $1"; }

$B/pandasm tests/bytecode/hello.pa $T/hello.abc >/dev/null 2>&1 && [ -s $T/hello.abc ] && ok "assemble hello.pa" || bad "assemble hello.pa"
echo "INFO abc version bytes: $(od -An -tu1 -j12 -N4 $T/hello.abc 2>/dev/null)"
out=$($B/chromo run-bytecode $T/hello.abc 2>/dev/null); rc=$?
[ "$rc" = 0 ] && ok "run-bytecode exit status 0" || bad "run-bytecode exit status ($rc)"
[ "$out" = "hello from ark bytecode" ] && ok "run-bytecode output exact" || bad "run-bytecode output: '$out'"
out=$(CHROMO_ARK_ARGS="--asm-interpreter=false" $B/chromo run-bytecode $T/hello.abc 2>/dev/null); [ "$out" = "hello from ark bytecode" ] && ok "repeatable (second run)" || bad "second run"

# JavaScript compiled by OpenHarmony's es2abc, run on our VM (needs build/es2abc)
if [ -x $B/es2abc ]; then
  $B/es2abc --output $T/js.abc tests/js/hello.js >/dev/null 2>&1 && [ -s $T/js.abc ] && ok "es2abc compiles tests/js/hello.js" || bad "es2abc compile js"
  out=$($B/chromo run-bytecode $T/js.abc 2>/dev/null); rc=$?
  [ "$rc" = 0 ] && [ "$out" = "$(printf 'hello from es2abc\nfib(20)=6765')" ] && ok "es2abc js: exact output + exit 0" || bad "es2abc js output/exit ($rc): $out"
  echo "INFO es2abc bytecode versions: $($B/es2abc --bc-version 2>&1 | head -1) / min $($B/es2abc --bc-min-version 2>&1 | head -1)"
  # ArkTS-subset fixture (TypeScript-compatible; copied to .ts, compiled with --extension ts). Verified on the device.
  cp arkts/hello-world/entry.ets $T/entry.ts
  $B/es2abc --extension ts --output $T/ets.abc $T/entry.ts >/dev/null 2>&1 && [ -s $T/ets.abc ] && ok "es2abc compiles the ArkTS-subset fixture" || bad "es2abc compile arkts fixture"
  out=$($B/chromo run-bytecode $T/ets.abc 2>/dev/null); rc=$?
  [ "$rc" = 0 ] && [ "$out" = "$(printf 'hello from the ArkTS fixture\nfib(20)=6765')" ] && ok "arkts fixture: exact output + exit 0" || bad "arkts fixture output/exit ($rc): $out"
else echo "SKIP es2abc tests (build/es2abc missing)"; fi

# chromo-side validation (does not reach the VM)
printf 'not an abc file at all, just text' > $T/junk.abc
$B/chromo run-bytecode $T/junk.abc >/dev/null 2>&1; [ $? = 1 ] && ok "junk.abc rejected by chromo (exit 1)" || bad "junk.abc exit"
head -c 100 $T/hello.abc > $T/trunc.abc
$B/chromo run-bytecode $T/trunc.abc >/dev/null 2>&1; [ $? = 1 ] && ok "truncated abc rejected by chromo (exit 1)" || bad "truncated exit"
printf 'PANDA\0\0\0' > $T/shorthdr.abc
$B/chromo run-bytecode $T/shorthdr.abc >/dev/null 2>&1; [ $? = 1 ] && ok "short header rejected (exit 1)" || bad "short header"

# observations
for f in throws noentry; do
  if $B/pandasm tests/bytecode/$f.pa $T/$f.abc >/dev/null 2>&1; then
    echo "OBSERVE $f.pa:"; $B/chromo run-bytecode $T/$f.abc 2>&1 | sed 's/^/    /' | head -8; echo "    chromo exit=${PIPESTATUS[0]}"
  else echo "OBSERVE $f.pa: pandasm failed"; fi
done
echo "OBSERVE hello.abc with the VM default (asm interpreter):"; timeout 30 $B/ark_js_vm $T/hello.abc 2>&1 | sed 's/^/    /' | head -6; echo "    vm exit=${PIPESTATUS[0]}"
echo "passed=$pass failed=$fail"; rm -rf $T; [ $fail = 0 ]
