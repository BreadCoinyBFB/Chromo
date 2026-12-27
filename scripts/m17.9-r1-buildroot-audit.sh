#!/data/data/com.termux/files/usr/bin/bash
# Chromo M17.9 R1 — read-only OpenHarmony/Ace build-root discovery.
# Writes only the report under ~/Chromo/reports (or CHROMO_REPORT_DIR).
set -u

HOME_DIR="${HOME:-$PWD}"
CHROMO_ROOT="${CHROMO_ROOT:-$HOME_DIR/Chromo}"
REPORT_DIR="${CHROMO_REPORT_DIR:-$CHROMO_ROOT/reports}"
mkdir -p "$REPORT_DIR" || { echo "Cannot create report directory: $REPORT_DIR" >&2; exit 2; }
REPORT="$REPORT_DIR/M17.9-R1-buildroot-audit.txt"
TMP="$REPORT.tmp.$$"
trap 'rm -f "$TMP"' EXIT

section() { printf '\n===== %s =====\n' "$1" >> "$TMP"; }
record() { printf '%s\n' "$*" >> "$TMP"; }

{
  echo "Chromo M17.9 R1 — Build-root and GN graph audit"
  echo "Generated: $(date 2>/dev/null || echo unknown)"
  echo "Host: $(uname -a 2>/dev/null || echo unknown)"
  echo "HOME: $HOME_DIR"
  echo "CHROMO_ROOT: $CHROMO_ROOT"
  echo "Purpose: read-only discovery; no build or source mutation is performed."
} > "$TMP"

section "TOOL AVAILABILITY"
for tool in git repo gn ninja hb python3 python cmake clang clang++ make; do
  if command -v "$tool" >/dev/null 2>&1; then
    record "$tool: $(command -v "$tool")"
    case "$tool" in
      gn|ninja|cmake|clang|clang++|python3)
        "$tool" --version 2>&1 | head -n 2 | sed 's/^/  version: /' >> "$TMP" || true ;;
    esac
  else
    record "$tool: NOT FOUND"
  fi
done

section "CANDIDATE SOURCE ROOTS"
ROOTS=()
for p in \
  "$CHROMO_ROOT" \
  "$HOME_DIR/OpenHarmony" "$HOME_DIR/openharmony" "$HOME_DIR/ohos" \
  "$HOME_DIR/OpenHarmony-v6.1-Release" "$HOME_DIR/openharmony-v6.1" \
  "$HOME_DIR/arkui_ace_engine" "$CHROMO_ROOT/third_party/arkui_ace_engine" \
  "$HOME_DIR/storage/shared/OpenHarmony" "$HOME_DIR/storage/shared/openharmony"; do
  if [ -d "$p" ]; then
    ROOTS+=("$p")
    record "FOUND: $p"
  fi
done
if [ "${#ROOTS[@]}" -eq 0 ]; then record "No standard candidate roots found."; fi

section "GIT CHECKOUTS AND PINNED REVISIONS"
for p in "${ROOTS[@]}"; do
  if [ -e "$p/.git" ]; then
    record "CHECKOUT: $p"
    record "  branch: $(git -C "$p" branch --show-current 2>/dev/null || echo unknown)"
    record "  commit: $(git -C "$p" rev-parse HEAD 2>/dev/null || echo unavailable)"
    record "  status: $(git -C "$p" status --short 2>/dev/null | head -n 12 | tr '\n' ';' )"
  fi
done
ACE="$CHROMO_ROOT/third_party/arkui_ace_engine"
if [ -d "$ACE" ]; then
  record "ACE_SOURCE: $ACE"
  record "ACE_COMMIT: $(git -C "$ACE" rev-parse HEAD 2>/dev/null || echo not-a-git-checkout)"
  if [ -f "$CHROMO_ROOT/third_party/arkui_ace_engine/PINNED_REVISION" ]; then
    record "ACE_PIN_FILE:"
    sed -n '1,12p' "$CHROMO_ROOT/third_party/arkui_ace_engine/PINNED_REVISION" | sed 's/^/  /' >> "$TMP"
  fi
else
  record "ACE_SOURCE: NOT FOUND at expected Chromo path"
fi

section "OPENHARMONY BUILD ROOT MARKERS"
for p in "${ROOTS[@]}"; do
  [ -d "$p" ] || continue
  record "-- scan root: $p"
  find "$p" -maxdepth 5 \
    \( -name .git -o -name node_modules -o -name .repo -o -name .cache -o -name out -o -name build \
       -o -name .gradle -o -name .npm \) -prune -o \
    -type f \( -name build.sh -o -name repo -o -name ohos.build -o -name productdefine.py \
       -o -name BUILD.gn -o -name .gn -o -name DEPS \) -print 2>/dev/null | head -n 160 | sed 's/^/  /' >> "$TMP"
done

section "GENERATED GN/NINJA GRAPHS"
GRAPH_COUNT=0
for p in "${ROOTS[@]}"; do
  [ -d "$p" ] || continue
  while IFS= read -r graph; do
    [ -n "$graph" ] || continue
    GRAPH_COUNT=$((GRAPH_COUNT + 1))
    record "GRAPH: $graph"
    dir="$(dirname "$graph")"
    [ -f "$dir/args.gn" ] && { record "  args.gn (first 100 lines):"; sed -n '1,100p' "$dir/args.gn" | sed 's/^/    /' >> "$TMP"; }
    if command -v ninja >/dev/null 2>&1; then
      ninja -C "$dir" -t targets all 2>/dev/null | grep -Ei 'ace|arkui|pipeline|render|frontend|adapter' | head -n 100 | sed 's/^/  target: /' >> "$TMP" || true
    fi
  done < <(find "$p" -maxdepth 9 \( -name .git -o -name node_modules -o -name .cache \) -prune -o -type f -name build.ninja -print 2>/dev/null | head -n 80)
done
record "TOTAL_GENERATED_GRAPHS_FOUND: $GRAPH_COUNT"

section "ACE GN IMPORTS AND BUILD DECLARATIONS"
if [ -d "$ACE" ]; then
  record "Ace BUILD.gn files (up to 120):"
  find "$ACE" -maxdepth 7 -type f -name BUILD.gn -print 2>/dev/null | head -n 120 | sed 's/^/  /' >> "$TMP"
  record "External GN imports referenced by Ace (up to 160 unique lines):"
  grep -RhsE '^import\("[^"].*"\)' "$ACE" --include='*.gn' --include='*.gni' 2>/dev/null \
    | sort -u | head -n 160 | sed 's/^/  /' >> "$TMP"
  record "Top-level Ace GN files:"
  find "$ACE" -maxdepth 2 -type f \( -name '*.gn' -o -name '*.gni' \) -print 2>/dev/null | sort | head -n 100 | sed 's/^/  /' >> "$TMP"
fi

section "CHROMO M17.9 BUILD CONFIGURATION REFERENCES"
if [ -d "$CHROMO_ROOT" ]; then
  grep -RInE 'arkui_ace_engine|ace_pipeline|CHROMO_BUILD_ACE|ace.*(gn|ninja)|GN_ROOT|OHOS_ROOT|OpenHarmony' \
    "$CHROMO_ROOT/CMakeLists.txt" "$CHROMO_ROOT/cmake" "$CHROMO_ROOT/scripts" \
    "$CHROMO_ROOT/docs" "$CHROMO_ROOT/include" 2>/dev/null | head -n 200 >> "$TMP" || true
fi

section "INITIAL DIAGNOSTIC"
if [ "$GRAPH_COUNT" -gt 0 ]; then
  record "RESULT: At least one generated Ninja graph exists. Check its args.gn and listed Ace-related targets above; this alone does not prove Android compatibility."
else
  record "RESULT: No generated build.ninja was found in the scanned roots. A genuine Ace target graph has not yet been generated/discovered."
fi
if [ ! -d "$ACE" ]; then
  record "BLOCKER: Pinned Ace source checkout is missing from the expected Chromo path."
fi
record "NEXT: Share this report file. Do not run guessed hb/gn target commands; target/product/toolchain must be selected from discovered source metadata."

mv "$TMP" "$REPORT"
trap - EXIT
printf 'M17.9 R1 audit complete.\nReport: %s\n' "$REPORT"
printf 'No source files or build configurations were modified.\n'
