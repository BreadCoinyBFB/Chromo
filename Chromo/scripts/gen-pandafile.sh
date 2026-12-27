#!/usr/bin/env bash
# Stage 2: generate headers for libpandafile (mirrors libpandafile/BUILD.gn + isa/BUILD.gn, v6.1-Release).
# Usage: scripts/gen-pandafile.sh [build-dir]
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
RC=$ROOT/third_party/arkcompiler_runtime_core
B=${1:-$ROOT/build}; G=$B/ark/gen; OUT=$G/libpandafile
[ -s "$G/plugin_options.yaml" ] || { echo "run scripts/gen-base.sh first"; exit 1; }
export RUBYOPT="-I$ROOT/scripts/rubyshim -rostruct -rerb_compat"
mkdir -p "$G/isa" "$OUT/include"
gen() { ruby "$RC/isa/gen.rb" --template "$1" --data "$2" --require "$3" --output "$4"; echo "  generated ${4#$G/}"; }

# isa_combine (no plugins enabled -> identity through YAML)
ruby "$RC/isa/combine.rb" -d "$RC/isa/isa.yaml" -o "$G/isa/isa.yaml"; echo "  generated isa/isa.yaml"
ISA=$G/isa/isa.yaml; REQ="$RC/isa/isapi.rb,$RC/libpandafile/pandafile_isapi.rb"; T=$RC/libpandafile/templates
for t in bytecode_instruction_enum_gen.h bytecode_instruction-inl_gen.h bytecode_emitter_def_gen.h bytecode_emitter_gen.h file_format_version.h; do
  gen "$T/$t.erb" "$ISA" "$REQ" "$OUT/include/$t"
done
gen "$T/type.h.erb" "$RC/libpandafile/types.yaml" "$RC/libpandafile/types.rb" "$OUT/type.h"
gen "$T/source_lang_enum.h.erb" "$G/plugin_options.yaml" "$RC/templates/plugin_options.rb" "$OUT/include/source_lang_enum.h"
for f in include/bytecode_instruction_enum_gen.h include/bytecode_instruction-inl_gen.h include/bytecode_emitter_def_gen.h include/bytecode_emitter_gen.h include/file_format_version.h type.h include/source_lang_enum.h; do
  [ -s "$OUT/$f" ] || { echo "FAILED: $OUT/$f missing or empty"; exit 1; }
done
echo "gen-pandafile: OK ($OUT)"
