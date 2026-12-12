#!/usr/bin/env bash
# Summarise a build log by error category so we fix classes of errors, not single files.
# Usage: scripts/ark-errors.sh build/ark-stage3.log
LOG=${1:?log}
echo "== failed objects: $(grep -c '^FAILED' "$LOG")"
echo "== missing headers (top 25)"
grep -oE "fatal error: '[^']+' file not found" "$LOG" | sort | uniq -c | sort -rn | head -25
echo "== undeclared identifiers (top 25)"
grep -oE "use of undeclared identifier '[^']+'" "$LOG" | sort | uniq -c | sort -rn | head -25
echo "== other error messages (top 30, paths stripped)"
grep -E "error:" "$LOG" | grep -vE "file not found|undeclared identifier" | sed -E 's|^[^ ]*: error: ||' | sort | uniq -c | sort -rn | head -30
echo "== files with most errors (top 10)"
grep -E "error:" "$LOG" | sed -E 's|^([^:]+):.*|\1|' | sort | uniq -c | sort -rn | head -10
