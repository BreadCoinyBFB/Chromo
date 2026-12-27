#!/data/data/com.termux/files/usr/bin/bash
set -euo pipefail
if [ "$#" -lt 2 ]; then echo "Usage: $0 <readelf-command> <shared-object> [shared-object ...]" >&2; exit 64; fi
READELF="$1"; shift
bad=0
for so in "$@"; do
  [ -s "$so" ] || { echo "[BLOCKED] missing/empty: $so"; bad=1; continue; }
  hdr="$($READELF -h "$so" 2>&1)" || { echo "[BLOCKED] unreadable ELF: $so"; bad=1; continue; }
  echo "$hdr" | grep -q 'Class:.*ELF64' || { echo "[BLOCKED] not ELF64: $so"; bad=1; }
  echo "$hdr" | grep -qi 'Machine:.*AArch64' || { echo "[BLOCKED] not AArch64: $so"; bad=1; }
  echo "$hdr" | grep -qi 'Type:.*DYN' || { echo "[BLOCKED] not shared object: $so"; bad=1; }
  dyn="$($READELF -d "$so" 2>&1)" || { echo "[BLOCKED] dynamic section unreadable: $so"; bad=1; continue; }
  if echo "$dyn" | grep -Eq 'libc\.so\.6|ld-linux|libpthread\.so\.0|libdl\.so\.2'; then echo "[BLOCKED] glibc/Linux dependency in Android target: $so"; bad=1; fi
  if echo "$dyn" | grep -Ei 'lib(ace|ark|hilog|rosen|window_manager|resource_manager)' | grep -q .; then
    echo "[INFO] Harmony/Ace dependency entries require runtime-closure review: $so"
  fi
  echo "[INFO] $(basename "$so") sha256=$(sha256sum "$so" | awk '{print $1}')"
  echo "$dyn" | grep 'Shared library:' || true
done
[ "$bad" -eq 0 ] || exit 1
echo 'R3 ELF STRUCTURAL CHECKS PASSED; Android runtime loading and HAP acceptance remain separate gates.'
