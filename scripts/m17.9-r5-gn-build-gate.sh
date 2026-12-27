#!/data/data/com.termux/files/usr/bin/bash
set -Eeuo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
ACE_ROOT="${CHROMO_ACE_ROOT:-third_party/arkui_ace_engine}"
OUT="${CHROMO_ACE_GN_OUT:-$ROOT/out/m17.9-r5-android-arm64}"
ARGS="${CHROMO_ACE_GN_ARGS:-$ROOT/config/m17.9-r5-android-args.gn}"
TARGETS_FILE="${CHROMO_ACE_TARGETS_FILE:-$ROOT/config/m17.9-r5-approved-targets.txt}"
mkdir -p build-m17.9-r5
LOG="$ROOT/build-m17.9-r5/M17.9-R5-GN-BUILD.log"
fail(){ echo "[R5 BLOCKED] $*" | tee -a "$LOG"; exit 2; }
: > "$LOG"
command -v gn >/dev/null || fail 'GN is not installed'
command -v ninja >/dev/null || fail 'Ninja is not installed'
command -v clang++ >/dev/null || fail 'clang++ is not installed'
[ -f "$ACE_ROOT/BUILD.gn" ] || fail "Ace BUILD.gn missing: $ACE_ROOT/BUILD.gn"
[ -f "$ARGS" ] || fail "Explicit GN args file required: $ARGS (R5 will not invent OHOS/Android args)"
[ -f "$TARGETS_FILE" ] || fail "Approved target list required: $TARGETS_FILE"
[ -s "$TARGETS_FILE" ] || fail 'Approved target list is empty'
if grep -Eq '^[[:space:]]*(#.*)?$' "$TARGETS_FILE"; then :; fi
if grep -Eq '^[[:space:]]*//build/ohos\.gni' "$ACE_ROOT/BUILD.gn" && ! grep -q 'chromo_ohos_gn_compat' "$ARGS"; then
 echo '[R5 INFO] Upstream root imports OHOS build definitions; Android compatibility layer must be supplied by the selected GN root.' | tee -a "$LOG"
fi
printf '[R5] GN version: ' | tee -a "$LOG"; gn --version | tee -a "$LOG"
printf '[R5] Generating graph at %s\n' "$OUT" | tee -a "$LOG"
# Root must be an explicitly supplied Chromo port root, not the immutable upstream checkout.
PORT_ROOT="${CHROMO_ACE_GN_ROOT:-$ROOT/ace-android-port}"
[ -f "$PORT_ROOT/BUILD.gn" ] || fail "Android port GN root missing: $PORT_ROOT/BUILD.gn. Do not run GN against upstream OHOS BUILD.gn directly."
gn gen "$OUT" --root="$PORT_ROOT" --args="$(cat "$ARGS")" 2>&1 | tee -a "$LOG" || fail 'gn gen failed'
[ -f "$OUT/build.ninja" ] || fail 'GN did not produce build.ninja'
while IFS= read -r target; do
 case "$target" in ''|\#*) continue;; esac
 gn desc "$OUT" "$target" outputs >/dev/null 2>>"$LOG" || fail "Target is not present in generated graph: $target"
 echo "[R5] graph target verified: $target" | tee -a "$LOG"
done < "$TARGETS_FILE"
printf '[R5] Graph generated and approved targets resolved. Compilation not yet claimed.\n' | tee -a "$LOG"
