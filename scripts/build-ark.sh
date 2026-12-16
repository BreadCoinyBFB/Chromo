#!/usr/bin/env bash
# Staged Ark build with live progress.  Usage: scripts/build-ark.sh stage1|stage2|stage3|stage4|stage5|stage6
# Env: CHROMO_JOBS=N (ninja -j), CHROMO_OPT=0..3 (default 1), CHROMO_STATUS_SECS=30
# Full log: build/ark-<stage>.log.  Uses ccache automatically if installed.
set -uo pipefail
cd "$(dirname "$0")/.."
STAGE=${1:-stage1}; mkdir -p build; LOG=build/ark-$STAGE.log
case $STAGE in
  stage1) TARGET=chromo_arkbase;    GENS="scripts/gen-base.sh" ;;
  stage2) TARGET=chromo_arkfile;    GENS="scripts/gen-base.sh scripts/gen-pandafile.sh" ;;
  stage3) TARGET=chromo_arkruntime; GENS="scripts/gen-base.sh scripts/gen-pandafile.sh scripts/extract-ecma-sources.sh" ;;
  stage6) TARGET=es2abc;            GENS="scripts/gen-base.sh scripts/gen-pandafile.sh scripts/gen-assembler.sh scripts/gen-frontend.sh scripts/extract-ecma-sources.sh scripts/extract-frontend-sources.sh" ;;
  stage5) TARGET=pandasm;           GENS="scripts/gen-base.sh scripts/gen-pandafile.sh scripts/gen-assembler.sh scripts/extract-ecma-sources.sh" ;;
  stage4) TARGET=ark_js_vm;         GENS="scripts/gen-base.sh scripts/gen-pandafile.sh scripts/extract-ecma-sources.sh" ;;
  *) echo "unknown stage $STAGE"; exit 2 ;;
esac
OPT=${CHROMO_OPT:-1}
CM=(-S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_C_FLAGS_RELEASE=-O$OPT" "-DCMAKE_CXX_FLAGS_RELEASE=-O$OPT" -DCHROMO_BUILD_ARK=ON)
if command -v ccache >/dev/null; then CM+=(-DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache); echo "ccache: on"; else echo "ccache: off (pkg install ccache to speed up rebuilds)"; fi
: > "$LOG"; START=$(date +%s)
el() { local t=$(( $(date +%s) - START )); printf '%02d:%02d' $((t/60)) $((t%60)); }
for g in $GENS; do
  echo "[$(el)] $g"; bash "$g" >> "$LOG" 2>&1 || { echo "GEN FAILED ($g) -- see $LOG"; tail -15 "$LOG"; exit 1; }
done
echo "[$(el)] configure (opt -O$OPT)"; cmake "${CM[@]}" >> "$LOG" 2>&1 || { echo "CONFIGURE FAILED"; tail -20 "$LOG"; exit 1; }
grep -E "^extract:" "$LOG" | tail -3
echo "[$(el)] building $TARGET (status every ${CHROMO_STATUS_SECS:-30}s; Ctrl-C is safe, rerun resumes)"
cmake --build build --target "$TARGET" -- -k 0 ${CHROMO_JOBS:+-j "$CHROMO_JOBS"} >> "$LOG" 2>&1 &
BP=$!
trap 'kill $BP 2>/dev/null; echo; echo "interrupted; log: $LOG"; exit 130' INT TERM
while kill -0 $BP 2>/dev/null; do
  sleep "${CHROMO_STATUS_SECS:-30}"
  cnt=$(grep -oE '^\[[0-9]+/[0-9]+\]' "$LOG" | tail -1)
  echo "[$(el)] ${cnt:-[starting]} failed=$(grep -c '^FAILED' "$LOG")"
done
wait $BP; rc=$?
echo "[$(el)] exit=$rc  log=$LOG ($(wc -l < "$LOG") lines)"
if [ $rc = 0 ]; then echo "STAGE $STAGE BUILT"; else bash scripts/ark-errors.sh "$LOG" | head -90; fi
exit $rc
