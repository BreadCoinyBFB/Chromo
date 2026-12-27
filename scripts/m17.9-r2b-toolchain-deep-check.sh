#!/data/data/com.termux/files/usr/bin/bash
# M17.9 R2b/R3: collect Android toolchain evidence locally; no upload needed.
set +e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
REPORT_DIR="$ROOT/reports"
OUT_DIR="$ROOT/build-m17.9-r2b-r3/toolchain-test"
REPORT="$REPORT_DIR/M17.9-R2b-toolchain-deep-check.txt"
SUMMARY="$REPORT_DIR/M17.9-R2b-toolchain-deep-check-summary.md"
BUNDLE="$ROOT/build-m17.9-r2b-r3/M17.9-R2b-toolchain-evidence.tar.gz"
mkdir -p "$REPORT_DIR" "$OUT_DIR"

{
  echo 'M17.9 R2b/R3 ANDROID TOOLCHAIN DEEP CHECK'
  echo "timestamp: $(date -Iseconds 2>/dev/null || date)"
  echo "project_root: $ROOT"
  echo
  echo '=== COMPILERS ==='
  command -v clang; command -v clang++
  clang --version 2>&1 | head -n 4
  clang++ --version 2>&1 | head -n 4
  echo
  echo '=== TARGET AND SYSROOT ==='
  clang -dumpmachine 2>&1
  echo "clang target sysroot: $(clang --target=aarch64-linux-android24 -print-sysroot 2>&1)"
  echo "clang resource dir: $(clang -print-resource-dir 2>&1)"
  echo
  echo '=== LINKER ==='
  command -v ld.lld 2>&1
  ld.lld --version 2>&1
  echo
  echo '=== ANDROID/BIONIC MACROS ==='
  printf '#include <sys/cdefs.h>\n' | clang --target=aarch64-linux-android24 -dM -E -x c - 2>&1 | grep -E '^#define (__ANDROID__|__BIONIC__)' || true
  echo
  echo '=== HEADER SEARCH ==='
  printf '' | clang --target=aarch64-linux-android24 -v -E -x c - 2>&1
  echo
  echo '=== LIBC HEADER CHECK ==='
  printf '#include <stdio.h>\n#include <sys/cdefs.h>\nint main(void){return 0;}\n' | clang --target=aarch64-linux-android24 -x c -fsyntax-only - 2>&1
  echo "libc_header_exit=$?"
  echo
  echo '=== SHARED LIBRARY SMOKE TEST ==='
  printf 'int chromo_probe(void) { return 42; }\n' > "$OUT_DIR/probe.c"
  clang --target=aarch64-linux-android24 -fPIC -shared "$OUT_DIR/probe.c" -o "$OUT_DIR/libchromo_probe.so" 2>&1
  COMPILE_RC=$?
  echo "shared_library_compile_exit=$COMPILE_RC"
  if [ "$COMPILE_RC" -eq 0 ]; then
    readelf -h "$OUT_DIR/libchromo_probe.so" 2>&1
    readelf -d "$OUT_DIR/libchromo_probe.so" 2>&1
    sha256sum "$OUT_DIR/libchromo_probe.so" 2>&1
  fi
  echo
  echo '=== NDK / SDK ENVIRONMENT ==='
  echo "ANDROID_NDK_HOME=${ANDROID_NDK_HOME:-unset}"
  echo "ANDROID_NDK_ROOT=${ANDROID_NDK_ROOT:-unset}"
  echo "ANDROID_HOME=${ANDROID_HOME:-unset}"
  echo "ANDROID_SDK_ROOT=${ANDROID_SDK_ROOT:-unset}"
  echo
  echo '=== GN / NINJA ==='
  command -v gn 2>&1; gn --version 2>&1
  command -v ninja 2>&1; ninja --version 2>&1
} > "$REPORT" 2>&1

# Compact summary for a quick in-terminal view.
{
  echo '# M17.9 R2b/R3 Toolchain Check'
  echo
  echo "- Report: reports/$(basename "$REPORT")"
  echo "- Shared-library smoke test: $(grep 'shared_library_compile_exit=' "$REPORT" | tail -n1 | cut -d= -f2)"
  echo "- Android macro check: $(grep -E '^#define (__ANDROID__|__BIONIC__)' "$REPORT" | tr '\n' ' ' )"
  echo "- GN: $(command -v gn 2>/dev/null || echo missing)"
  echo "- Ninja: $(command -v ninja 2>/dev/null || echo missing)"
  echo
  echo 'Full compiler, sysroot, header, linker, ELF and environment evidence is in the text report.'
} > "$SUMMARY"

# Package evidence on-device. This archive stays in the project build directory.
tar -czf "$BUNDLE" -C "$ROOT" \
  "reports/$(basename "$REPORT")" \
  "reports/$(basename "$SUMMARY")" \
  "build-m17.9-r2b-r3/toolchain-test/probe.c" \
  $( [ -f "$OUT_DIR/libchromo_probe.so" ] && echo 'build-m17.9-r2b-r3/toolchain-test/libchromo_probe.so' )

printf 'M17.9 R2b/R3 TOOLCHAIN CHECK COMPLETE\n'
printf 'Report: %s\n' "$REPORT"
printf 'Summary: %s\n' "$SUMMARY"
printf 'Evidence archive: %s\n' "$BUNDLE"
printf '\n'
cat "$SUMMARY"
