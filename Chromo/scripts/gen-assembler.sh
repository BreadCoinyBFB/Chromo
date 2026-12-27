#!/usr/bin/env bash
# Stage 5: generate headers/sources for libarkassembler (mirrors assembler/BUILD.gn, v6.1-Release).
# Usage: scripts/gen-assembler.sh [build-dir]
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
RC=$ROOT/third_party/arkcompiler_runtime_core; A=$RC/assembler
B=${1:-$ROOT/build}; G=$B/ark/gen; OUT=$G/assembler
[ -s "$G/isa/isa.yaml" ] || { echo "run scripts/gen-pandafile.sh first"; exit 1; }
export RUBYOPT="-I$ROOT/scripts/rubyshim -rostruct -rerb_compat"
mkdir -p "$OUT"
gen() { ruby "$RC/isa/gen.rb" --template "$1" --data "$2" --require "$3" --output "$4"; echo "  generated assembler/$(basename "$4")"; }
REQ="$RC/isa/isapi.rb,$A/asm_isapi.rb,$RC/libpandafile/pandafile_isapi.rb"
for t in isa.h function_collect_string.cpp ins_emit.h ins_to_string.cpp ins_create_api.h opcode_parsing.h operand_types_print.h assembly-ins.h; do
  gen "$A/templates/$t.erb" "$G/isa/isa.yaml" "$REQ" "$OUT/$t"
done
gen "$A/templates/meta_gen.cpp.erb" "$A/metadata.yaml" "$A/asm_metadata.rb" "$OUT/meta_gen.h"
gen "$A/extensions/register_extensions.h.erb" "$G/plugin_options.yaml" "$RC/templates/plugin_options.rb" "$OUT/register_extensions.h"
for f in isa.h function_collect_string.cpp ins_emit.h ins_to_string.cpp ins_create_api.h opcode_parsing.h operand_types_print.h assembly-ins.h meta_gen.h register_extensions.h; do
  [ -s "$OUT/$f" ] || { echo "FAILED: $OUT/$f missing or empty"; exit 1; }
done
echo "gen-assembler: OK ($OUT)"
