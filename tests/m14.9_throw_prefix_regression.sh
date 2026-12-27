#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${1:-${CHROMO_BIN:-$ROOT/build/chromo}}"
if [[ ! -x "$CH" ]]; then
  echo "missing Chromo executable: $CH" >&2
  exit 2
fi
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
cp "$ROOT/modules.abc" "$TMP/prefix.abc"
OFFSET="$(wc -c < "$TMP/prefix.abc" | tr -d ' ')"
# API-12 prefixed throw instructions:
# FE 09 34 12 => throw.undefinedifholewithname @4660
# FE 07 05    => throw.ifsupernotcorrectcall +5
printf '\xfe\x09\x34\x12\xfe\x07\x05' >> "$TMP/prefix.abc"
OUT="$("$CH" abc decode "$TMP/prefix.abc" "$OFFSET" 7 2>&1)"
grep -Fq 'throw.undefinedifholewithname @4660' <<<"$OUT"
grep -Fq 'throw.ifsupernotcorrectcall +5' <<<"$OUT"
# Truncated prefixed operand must be rejected, not partially decoded.
cp "$ROOT/modules.abc" "$TMP/truncated.abc"
TOFF="$(wc -c < "$TMP/truncated.abc" | tr -d ' ')"
printf '\xfe\x09\x34' >> "$TMP/truncated.abc"
if "$CH" abc decode "$TMP/truncated.abc" "$TOFF" 3 >"$TMP/out" 2>&1; then
  echo "truncated throw prefix unexpectedly accepted" >&2
  exit 1
fi
grep -Fq 'truncated throw.undefinedifholewithname string-id' "$TMP/out"
echo '[M14.9] API-12 throw-prefix operand decoding and truncation rejection: PASS'
