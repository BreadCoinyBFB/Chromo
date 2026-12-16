#!/usr/bin/env bash
# Summarise a build log by error category so we fix classes of errors, not single files.
# Usage: scripts/ark-errors.sh build/ark-stage3.log
LOG=${1:?log}
echo "== failed objects: $(grep -c '^FAILED' "$LOG")"
echo "== link: undefined symbols (count, top 40)"
echo "total undefined: $(grep -c 'undefined symbol' "$LOG")"
grep -oE "undefined symbol: .*" "$LOG" | sed -E 's/undefined symbol: //' | sort | uniq -c | sort -rn | head -40
echo "== link: other errors"; grep -E "ld.lld: error|linker command failed" "$LOG" | grep -v "undefined symbol" | sort | uniq -c | head -10
echo "== missing headers (top 25)"
grep -oE "fatal error: '[^']+' file not found" "$LOG" | sort | uniq -c | sort -rn | head -25
echo "== undeclared identifiers (top 25)"
grep -oE "use of undeclared identifier '[^']+'" "$LOG" | sort | uniq -c | sort -rn | head -25
echo "== other error messages (top 30, paths stripped)"
grep -E "error:" "$LOG" | grep -vE "file not found|undeclared identifier" | sed -E 's|^[^ ]*: error: ||' | sort | uniq -c | sort -rn | head -30
echo "== files with most errors (top 10)"
grep -E "error:" "$LOG" | sed -E 's|^([^:]+):.*|\1|' | sort | uniq -c | sort -rn | head -10
echo "== undefined symbols at link time (demangled, grouped by namespace::class, top 30)"
grep -oE "undefined symbol: .*" "$LOG" | sed 's/^undefined symbol: //' | sort -u > "${TMPDIR:-/tmp}/ark_undef.txt"
echo "total distinct: $(wc -l < "${TMPDIR:-/tmp}/ark_undef.txt")"
( command -v c++filt >/dev/null && c++filt < "${TMPDIR:-/tmp}/ark_undef.txt" || cat "${TMPDIR:-/tmp}/ark_undef.txt" ) \
  | sed -E 's/\(.*//; s/<.*//' | awk -F'::' 'NF>=3{print $1"::"$2"::"$3; next}{print $0}' | sort | uniq -c | sort -rn | head -30
