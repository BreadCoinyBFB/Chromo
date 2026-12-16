#!/usr/bin/env bash
# Stage 6: generated inputs for abc2program, es2panda (es2abc) and merge_abc (protobuf).
# Mirrors abc2program/BUILD.gn, es2panda/BUILD.gn, merge_abc/BUILD.gn (v6.1-Release). Usage: scripts/gen-frontend.sh [build-dir]
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
RC=$ROOT/third_party/arkcompiler_runtime_core; FE=$ROOT/third_party/arkcompiler_ets_frontend
B=${1:-$ROOT/build}; G=$B/ark/gen
[ -s "$G/isa/isa.yaml" ] || { echo "run scripts/gen-pandafile.sh first"; exit 1; }
command -v protoc >/dev/null || { echo "protoc missing (pkg install protobuf)"; exit 1; }
export RUBYOPT="-I$ROOT/scripts/rubyshim -rostruct -rerb_compat"
gen() { ruby "$RC/isa/gen.rb" --template "$1" --data "$2" --require "$3" --output "$4"; echo "  generated ${4#$G/}"; }

# --- abc2program (ark_isa_gen "isa_gen_abc2program" + abc_type_convert_cpp)
mkdir -p "$G/abc2program"
for t in abc_opcode_convert.cpp abc_inst_convert.cpp program_dump_utils.cpp; do
  gen "$RC/abc2program/common/$t.erb" "$G/isa/isa.yaml" "$RC/isa/isapi.rb,$RC/assembler/asm_isapi.rb,$RC/libpandafile/pandafile_isapi.rb" "$G/abc2program/$t"
done
gen "$RC/abc2program/common/abc_type_convert.cpp.erb" "$RC/libpandafile/types.yaml" "$RC/libpandafile/types.rb" "$G/abc2program/abc_type_convert.cpp"

# --- es2panda: keyword tables (scripts/gen_keywords.sh: ruby GENERATOR TEMPLATE OUTDIR/OUTPUT) and ISA headers
E=$FE/es2panda; mkdir -p "$G/es2panda/gen"
for t in keywords.h keywordsMap.h; do
  ruby "$E/lexer/scripts/keywords.rb" "$E/lexer/templates/$t.erb" "$G/es2panda/gen/$t"; echo "  generated es2panda/gen/$t"
done
for t in isa.h formats.h; do
  gen "$E/compiler/templates/$t.erb" "$G/isa/isa.yaml" "$RC/isa/isapi.rb" "$G/es2panda/gen/$t"
done

# --- bytecode optimizer OPTIONS header only (aot/options.cpp includes bytecodeopt_options.h unconditionally;
#     the optimizer itself stays off: ENABLE_BYTECODE_OPT is not defined)
BO=$RC/bytecode_optimizer; mkdir -p "$G/bytecode_optimizer/generated"
gen "$RC/templates/options/options.h.erb" "$BO/options.yaml" "$RC/templates/common.rb" "$G/bytecode_optimizer/generated/bytecodeopt_options_gen.h"

# --- compiler OPTIONS headers only (compiler_options.h used by aot/options.cpp; compiler/BUILD.gn rules compiler_options_gen_h, cpu_features_gen_inc)
C=$RC/compiler; mkdir -p "$G/compiler/generated"
gen "$RC/templates/options/options.h.erb" "$C/compiler.yaml" "$RC/templates/common.rb" "$G/compiler/generated/compiler_options_gen.h"
gen "$RC/templates/cpu_features.inc.erb" "$C/compiler.yaml" "$RC/templates/common.rb" "$G/compiler/generated/cpu_features.inc"

# --- merge_abc protobuf messages (action arkcompiler_generate_proto)
M=$FE/merge_abc; P=$G/merge_abc/protos_generated; mkdir -p "$P"
PROTOS="annotation assemblyDebug assemblyField assemblyFileLocation assemblyFunction assemblyIns assemblyLabel assemblyLiterals assemblyProgram assemblyRecord assemblyType compositeProgram ideHelpers meta"
files=(); for p in $PROTOS; do files+=("protos/$p.proto"); done
( cd "$M" && protoc --proto_path protos --cpp_out "$P" --experimental_allow_proto3_optional "${files[@]}" )
echo "  generated $(ls "$P"/*.pb.cc | wc -l) protobuf .pb.cc files"

for f in abc2program/abc_opcode_convert.cpp abc2program/abc_inst_convert.cpp abc2program/program_dump_utils.cpp abc2program/abc_type_convert.cpp \
         compiler/generated/compiler_options_gen.h compiler/generated/cpu_features.inc es2panda/gen/keywords.h es2panda/gen/keywordsMap.h es2panda/gen/isa.h es2panda/gen/formats.h merge_abc/protos_generated/meta.pb.cc; do
  [ -s "$G/$f" ] || { echo "FAILED: $G/$f missing or empty"; exit 1; }
done
echo "gen-frontend: OK"
