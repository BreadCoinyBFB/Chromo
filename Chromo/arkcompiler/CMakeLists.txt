# Chromo-owned CMake for building pinned OpenHarmony Ark sources under Termux (Bionic, arm64).
# Opt-in: cmake -DCHROMO_BUILD_ARK=ON.  Source lists/defines are transcribed from the
# v6.1-Release GN files (libpandabase/BUILD.gn, runtime_core/BUILD.gn, ark_config.gni).
set(ARK_RC      ${CMAKE_SOURCE_DIR}/third_party/arkcompiler_runtime_core)
set(ARK_SECUREC ${CMAKE_SOURCE_DIR}/third_party/bounds_checking_function)
set(ARK_GEN     ${CMAKE_BINARY_DIR}/ark/gen)      # produced by scripts/gen-base.sh
foreach(d ${ARK_RC} ${ARK_SECUREC})
  if(NOT EXISTS ${d})
    message(FATAL_ERROR "missing ${d}: run scripts/pin-sources.sh and clone bounds_checking_function")
  endif()
endforeach()
if(NOT EXISTS ${ARK_GEN}/libpandabase/ark_version.h)
  message(FATAL_ERROR "generated headers missing: run scripts/gen-base.sh first")
endif()
find_path(NLOHMANN_INC nlohmann/json.hpp REQUIRED)

# --- securec (bounds_checking_function) ---
file(GLOB SECUREC_SRC ${ARK_SECUREC}/src/*.c)
add_library(chromo_securec STATIC ${SECUREC_SRC})
target_include_directories(chromo_securec PUBLIC ${ARK_SECUREC}/include PRIVATE ${ARK_SECUREC}/src)
set_target_properties(chromo_securec PROPERTIES POSITION_INDEPENDENT_CODE ON C_STANDARD 99)
target_compile_options(chromo_securec PRIVATE -Wno-everything)

# --- Panda compile settings (ark_public_config for the non-OHOS/non-mac unix branch, arm64) ---
add_library(chromo_ark_config INTERFACE)
target_compile_definitions(chromo_ark_config INTERFACE
  PANDA_TARGET_MOBILE_WITH_MANAGED_LIBS=1 PANDA_TARGET_UNIX PANDA_USE_FUTEX
  PANDA_TARGET_ARM64 PANDA_TARGET_64 PANDA_ENABLE_GLOBAL_REGISTER_VARIABLES PANDA_USE_32_BIT_POINTER NDEBUG)
option(CHROMO_PANDA_LINUX_DEFINES "Also define PANDA_TARGET_LINUX (as the GN is_linux host build does)" OFF)
if(CHROMO_PANDA_LINUX_DEFINES)
  target_compile_definitions(chromo_ark_config INTERFACE PANDA_TARGET_LINUX PANDA_WITH_BYTECODE_OPTIMIZER PANDA_WITH_COMPILER)
endif()
target_compile_options(chromo_ark_config INTERFACE
  $<$<COMPILE_LANGUAGE:CXX>:-std=c++17 -fno-rtti -fno-exceptions -Wno-invalid-offsetof
    -Wno-gnu-statement-expression -Wno-unused-parameter -Wno-unused-result>)
target_compile_options(chromo_ark_config INTERFACE
  $<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/compat/chromo_bionic_compat.h>)
target_include_directories(chromo_ark_config INTERFACE
  ${ARK_RC} ${ARK_RC}/libpandabase ${ARK_RC}/libpandabase/include ${ARK_RC}/libpandabase/include/libpandabase
  ${ARK_RC}/platforms
  ${ARK_GEN}/libpandabase ${ARK_GEN}/libpandabase/include ${ARK_GEN} ${NLOHMANN_INC})

# --- libarkbase (libpandabase) ---
set(L ${ARK_RC}/libpandabase)
set(P ${ARK_RC}/platforms/unix/libpandabase)
add_library(chromo_arkbase STATIC
  ${L}/mem/arena_allocator.cpp ${L}/mem/base_mem_stats.cpp ${L}/mem/code_allocator.cpp
  ${L}/mem/mem_config.cpp ${L}/mem/pool_manager.cpp ${L}/mem/pool_map.cpp
  ${L}/os/native_stack.cpp ${L}/os/property.cpp ${L}/os/stackGuard.cpp ${L}/os/stacktrace_stub.cpp ${L}/os/time.cpp
  ${L}/trace/trace.cpp
  ${L}/utils/json_builder.cpp ${L}/utils/json_parser.cpp ${L}/utils/logger.cpp ${L}/utils/time.cpp
  ${L}/utils/timers.cpp ${L}/utils/type_converter.cpp ${L}/utils/utf.cpp ${L}/utils/workerQueue.cpp
  ${P}/error.cpp ${P}/file.cpp ${P}/filesystem.cpp ${P}/library_loader_resolve_symbol.cpp ${P}/mem.cpp
  ${P}/native_stack.cpp ${P}/property.cpp ${P}/thread.cpp ${P}/trace.cpp
  ${P}/library_loader_load.cpp
  ${L}/os/filesystem.cpp ${P}/exec.cpp ${P}/futex/fmutex.cpp ${P}/futex/mutex.cpp
  ${L}/arch/aarch64/cpu_features.cpp)
target_link_libraries(chromo_arkbase PUBLIC chromo_ark_config chromo_securec)
set_target_properties(chromo_arkbase PROPERTIES POSITION_INDEPENDENT_CODE ON)

# --- Stage 2: libziparchive + libpandafile (needs scripts/gen-pandafile.sh) ---
if(EXISTS ${ARK_GEN}/libpandafile/type.h)
  find_package(ZLIB REQUIRED)
  # minizip lives in zlib's *source* tree (contrib/minizip), not in Termux's zlib package.
  set(ARK_ZLIB ${CMAKE_SOURCE_DIR}/third_party/zlib)
  if(NOT EXISTS ${ARK_ZLIB}/contrib/minizip/unzip.c)
    message(FATAL_ERROR "missing ${ARK_ZLIB}/contrib/minizip: run scripts/pin-sources.sh (clones third_party_zlib)")
  endif()
  add_library(chromo_minizip STATIC ${ARK_ZLIB}/contrib/minizip/ioapi.c ${ARK_ZLIB}/contrib/minizip/unzip.c
    ${ARK_ZLIB}/contrib/minizip/zip.c)
  # -idirafter: provide contrib/minizip/*.h without letting the repo's zlib.h shadow Termux's.
  target_compile_options(chromo_minizip PUBLIC "SHELL:-idirafter ${ARK_ZLIB}")
  target_compile_options(chromo_minizip PRIVATE -Wno-everything)
  target_compile_definitions(chromo_minizip PUBLIC IOAPI_NO_64)
  target_link_libraries(chromo_minizip PUBLIC ZLIB::ZLIB)
  set_target_properties(chromo_minizip PROPERTIES POSITION_INDEPENDENT_CODE ON)

  add_library(chromo_arkziparchive STATIC ${ARK_RC}/libziparchive/zip_archive.cpp)
  target_include_directories(chromo_arkziparchive PUBLIC ${ARK_RC}/libziparchive ${ARK_RC}/libpandabase)
  target_link_libraries(chromo_arkziparchive PUBLIC chromo_arkbase chromo_minizip ZLIB::ZLIB)
  set_target_properties(chromo_arkziparchive PROPERTIES POSITION_INDEPENDENT_CODE ON)

  set(F ${ARK_RC}/libpandafile)
  add_library(chromo_arkfile STATIC
    ${F}/annotation_data_accessor.cpp ${F}/bytecode_emitter.cpp ${F}/class_data_accessor.cpp
    ${F}/code_data_accessor.cpp ${F}/debug_data_accessor.cpp ${F}/debug_info_extractor.cpp
    ${F}/field_data_accessor.cpp ${F}/file.cpp ${F}/file_format_version.cpp ${F}/file_item_container.cpp
    ${F}/file_items.cpp ${F}/file_writer.cpp ${F}/literal_data_accessor.cpp ${F}/method_data_accessor.cpp
    ${F}/method_handle_data_accessor.cpp ${F}/module_data_accessor.cpp ${F}/pgo.cpp ${F}/util/collect_util.cpp)
  target_include_directories(chromo_arkfile PUBLIC ${F} ${ARK_RC}/libziparchive
    ${ARK_GEN}/libpandafile ${ARK_GEN}/libpandafile/include)
  target_link_libraries(chromo_arkfile PUBLIC chromo_arkbase chromo_arkziparchive ZLIB::ZLIB)
  set_target_properties(chromo_arkfile PROPERTIES POSITION_INDEPENDENT_CODE ON)
else()
  message(STATUS "libpandafile generated headers not found: stage2 targets disabled (run scripts/gen-pandafile.sh)")
endif()

# --- Stage 3: ets_runtime engine (needs scripts/extract-ecma-sources.sh) ---
set(ARK_ETS ${CMAKE_SOURCE_DIR}/third_party/arkcompiler_ets_runtime)
if(TARGET chromo_arkfile AND EXISTS ${CMAKE_BINARY_DIR}/ark/ecma_sources.cmake)
  enable_language(ASM)
  include(${CMAKE_BINARY_DIR}/ark/ecma_sources.cmake)
  option(CHROMO_ARK_INTL "Build ets_runtime with Intl (upstream default; the Intl-off config is not self-contained at this tag)" ON)
  set(_ark_srcs ${ECMA_SOURCES} ${CMAKE_CURRENT_SOURCE_DIR}/compat/ohos_init_data.cpp)
  if(CHROMO_ARK_INTL)
    find_library(ICU_UC icuuc REQUIRED)
    find_library(ICU_I18N icui18n REQUIRED)
    find_library(ICU_DATA icudata REQUIRED)
    list(APPEND _ark_srcs ${ECMA_INTL_SOURCES})
  endif()
  # common_components heap/mutator/memory runtime (libarkcommon-runtime) and upstream's own mock AOT-stub set
  # (ecmascript/compiler/mock: defines _binary_stub_an_* as a 1-byte "no stub" blob, as GN does without compiled stubs).
  if(DEFINED ECMA_COMMON_SOURCES)
    list(APPEND _ark_srcs ${ECMA_COMMON_SOURCES})
  endif()
  file(GLOB _ark_mock_srcs ${ARK_ETS}/ecmascript/compiler/mock/*.cpp)
  list(APPEND _ark_srcs ${_ark_mock_srcs})
  list(REMOVE_DUPLICATES _ark_srcs)
  # libc++ removed generic std::char_traits<unsigned char>. Files listed in char_traits_files.txt are compiled
  # through generated wrappers that define it first (OpenHarmony sources stay untouched; no compiler-flag tricks).
  file(STRINGS ${CMAKE_CURRENT_SOURCE_DIR}/char_traits_files.txt _ct_files REGEX "^[^#]")
  foreach(_f ${_ct_files})
    list(REMOVE_ITEM _ark_srcs ${ARK_ETS}/${_f})
    string(REPLACE "/" "_" _w ${_f})
    set(_wp ${CMAKE_BINARY_DIR}/ark/wrappers/${_w})
    file(GENERATE OUTPUT ${_wp}
      CONTENT "#include \"${CMAKE_CURRENT_SOURCE_DIR}/compat/chromo_char_traits.h\"\n#include \"${_f}\"\n")
    list(APPEND _ark_srcs ${_wp})
  endforeach()
  add_library(chromo_arkruntime STATIC ${_ark_srcs})
  # common_components headers include each other relative to common_components/ (GN puts it on the include path);
  # scoped to those sources only so nothing already built changes.
  if(DEFINED ECMA_COMMON_SOURCES)
    set_source_files_properties(${ECMA_COMMON_SOURCES} PROPERTIES INCLUDE_DIRECTORIES ${ARK_ETS}/common_components)
  endif()
  target_include_directories(chromo_arkruntime PUBLIC ${ARK_ETS} ${ARK_ETS}/ecmascript/napi/include ${ARK_RC}/common_interfaces
    ${CMAKE_CURRENT_SOURCE_DIR}/compat/include)
  # Transcribed from ark_jsruntime_common_config for target_os=="android", arm64, release, standalone.
  # NOT defined on purpose: EXCLUDE_C_INTERPRETER (keep the portable C interpreter; upstream Android-arm64 relies on
  # compiler-generated asm-interpreter stubs), ARK_HYBRID/PANDA_JS_ETS_HYBRID_MODE, USE_CMC_GC, ENABLE_HILOG, ENABLE_QOS.
  target_compile_definitions(chromo_arkruntime PUBLIC
    STANDALONE_MODE NEXT_OPTIMIZATION_MACRO LATEST_OPTIMIZATION_MACRO CMC_LCOV_EXCL USE_CMS_GC=0
    ANDROID_PLATFORM PANDA_TARGET_ANDROID PANDA_TARGET_UNIX PANDA_USE_FUTEX
    ENABLE_COW_ARRAY NDEBUG
    # llvm/Config/abi-breaking.h otherwise leaves a reference to llvm::DisableABIBreakingChecks (no libLLVM linked)
    LLVM_DISABLE_ABI_BREAKING_CHECKS_ENFORCING=1
    # GN: STUB_AN_FILE="${stub_an_file_path}" (path of the AOT stub file; AOT is unused in M1)
    "STUB_AN_FILE=\"stub.an\"")
  target_compile_options(chromo_arkruntime PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-funwind-tables -fasynchronous-unwind-tables -fno-rtti -std=c++17 -w
      -Wno-unknown-warning-option -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference
      -Wno-missing-template-arg-list-after-template-kw>)
  if(CHROMO_ARK_INTL)
    target_compile_definitions(chromo_arkruntime PUBLIC ARK_SUPPORT_INTL)
    target_link_libraries(chromo_arkruntime PUBLIC ${ICU_UC} ${ICU_I18N} ${ICU_DATA})
  else()
    target_compile_definitions(chromo_arkruntime PUBLIC ARK_NOT_SUPPORT_INTL_GLOBAL)
  endif()
  target_link_libraries(chromo_arkruntime PUBLIC chromo_arkfile)
else()
  message(STATUS "stage3 disabled: run scripts/extract-ecma-sources.sh (needs stage2 targets too)")
endif()

# --- Stage 4: ark_js_vm (standalone VM executable; sources: ets_runtime/ecmascript/js_vm/main.cpp) ---
if(TARGET chromo_arkruntime AND EXISTS ${ARK_ETS}/ecmascript/js_vm/main.cpp)
  add_executable(ark_js_vm ${ARK_ETS}/ecmascript/js_vm/main.cpp)
  target_link_libraries(ark_js_vm PRIVATE chromo_arkruntime)
  target_link_options(ark_js_vm PRIVATE -Wl,--error-limit=0)  # report ALL undefined symbols
  target_compile_options(ark_js_vm PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-w -Wno-unknown-warning-option -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference -Wno-missing-template-arg-list-after-template-kw>)
  # next to the chromo binary, where `chromo run-bytecode` looks first
  set_target_properties(ark_js_vm PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

# --- Stage 5: OpenHarmony's own assembler (pandasm: .pa assembly text -> .abc), needs scripts/gen-assembler.sh ---
# Sources/defines transcribed from runtime_core/assembler/BUILD.gn (libarkassembler_sources, arkassembler_public_config).
if(TARGET chromo_arkfile AND EXISTS ${ARK_GEN}/assembler/isa.h)
  set(A ${ARK_RC}/assembler)
  add_library(chromo_arkassembler STATIC
    ${ARK_GEN}/assembler/function_collect_string.cpp ${ARK_GEN}/assembler/ins_to_string.cpp
    ${A}/annotation.cpp ${A}/assembly-emitter.cpp ${A}/assembly-ins.cpp ${A}/assembly-parser.cpp
    ${A}/assembly-program.cpp ${A}/assembly-type.cpp ${A}/context.cpp ${A}/emit-item.cpp
    ${A}/extensions/ecmascript_meta.cpp ${A}/extensions/extensions.cpp ${A}/lexer.cpp ${A}/meta.cpp)
  target_include_directories(chromo_arkassembler PUBLIC ${A} ${ARK_GEN}/assembler ${ARK_GEN}/libpandabase)
  target_compile_definitions(chromo_arkassembler PUBLIC PANDA_WITH_ECMASCRIPT)
  target_compile_options(chromo_arkassembler PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-w -Wno-unknown-warning-option
    -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference -Wno-missing-template-arg-list-after-template-kw>)
  target_link_libraries(chromo_arkassembler PUBLIC chromo_arkfile chromo_arkbase)
  set_target_properties(chromo_arkassembler PROPERTIES POSITION_INDEPENDENT_CODE ON)

  add_executable(pandasm ${A}/pandasm.cpp)
  target_link_libraries(pandasm PRIVATE chromo_arkassembler)
  target_compile_options(pandasm PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-w -Wno-unknown-warning-option
    -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference>)
  set_target_properties(pandasm PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
else()
  message(STATUS "stage5 disabled: run scripts/gen-assembler.sh")
endif()

# --- Stage 6: es2abc (ArkTS/JS/TS frontend). Needs gen-assembler.sh, gen-frontend.sh, extract-frontend-sources.sh ---
# Transcribed from es2panda/BUILD.gn, merge_abc/BUILD.gn, abc2program/BUILD.gn (v6.1-Release). ENABLE_BYTECODE_OPT is
# deliberately NOT defined (bytecode optimizer/compiler libraries are skipped; documented deviation).
set(ARK_FE ${CMAKE_SOURCE_DIR}/third_party/arkcompiler_ets_frontend)
if(TARGET chromo_arkassembler AND EXISTS ${ARK_GEN}/es2panda/gen/keywords.h
   AND EXISTS ${CMAKE_BINARY_DIR}/ark/frontend_sources.cmake)
  include(${CMAKE_BINARY_DIR}/ark/frontend_sources.cmake)
  find_package(protobuf CONFIG REQUIRED)
  if(NOT ICU_UC)
    find_library(ICU_UC icuuc REQUIRED)
  endif()

  # abc2program: same (no-exception) options as the other base libraries, as in GN.
  add_library(chromo_arkabc2program STATIC
    ${ARK_GEN}/abc2program/abc_inst_convert.cpp ${ARK_GEN}/abc2program/abc_opcode_convert.cpp
    ${ARK_GEN}/abc2program/abc_type_convert.cpp ${ARK_GEN}/abc2program/program_dump_utils.cpp
    ${ABC2PROGRAM_SOURCES})
  target_include_directories(chromo_arkabc2program PUBLIC ${ARK_RC}/abc2program ${ARK_GEN}/abc2program)
  target_compile_options(chromo_arkabc2program PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-w -Wno-unknown-warning-option
    -Wno-c++20-designator -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference>)
  target_link_libraries(chromo_arkabc2program PUBLIC chromo_arkassembler)

  # Option objects es2abc's option parser writes to (the compiler/optimizer libraries themselves are not built).
  # DEVIATION: compat/bytecodeopt_shim.* is a minimal stand-in for BytecodeAnalysisResults (the real header pulls in the compiler IR);
  # the optimizer is not built.
  add_library(chromo_arkoptions STATIC ${ARK_RC}/compiler/compiler_options.cpp ${CMAKE_CURRENT_SOURCE_DIR}/compat/bytecodeopt_options.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/compat/bytecodeopt_shim.cpp)
  target_include_directories(chromo_arkoptions PUBLIC ${ARK_RC}/compiler ${ARK_GEN}/compiler/generated ${ARK_GEN}/bytecode_optimizer)
  target_compile_options(chromo_arkoptions PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-w -Wno-unknown-warning-option -Wno-c++11-narrowing>)
  target_link_libraries(chromo_arkoptions PUBLIC chromo_arkbase)

  # Frontend targets use C++ exceptions. The base libraries propagate -fno-exceptions, so these targets take only their
  # include dirs and definitions (not their compile options) and link the archives by file path.
  function(chromo_fe_target tgt)
    foreach(dep chromo_ark_config chromo_securec chromo_arkbase chromo_arkfile chromo_arkziparchive chromo_arkassembler chromo_arkabc2program)
      get_target_property(_i ${dep} INTERFACE_INCLUDE_DIRECTORIES)
      get_target_property(_d ${dep} INTERFACE_COMPILE_DEFINITIONS)
      if(_i)
        target_include_directories(${tgt} PRIVATE ${_i})
      endif()
      if(_d)
        target_compile_definitions(${tgt} PRIVATE ${_d})
      endif()
    endforeach()
    target_include_directories(${tgt} PRIVATE ${ARK_RC}/libpandabase/include/libpandabase/mem ${ARK_RC}/libziparchive
      ${ARK_GEN}/bytecode_optimizer ${ARK_RC}/compiler ${ARK_GEN}/compiler/generated)
    target_compile_options(${tgt} PRIVATE "SHELL:-idirafter ${ARK_ZLIB}")
    target_compile_options(${tgt} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-std=c++17 -fexceptions -fno-rtti -w -Wno-unknown-warning-option
      -Wno-c++20-designator -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference -Wno-missing-template-arg-list-after-template-kw>)
    add_dependencies(${tgt} chromo_arkabc2program chromo_arkoptions)
  endfunction()

  set(PROTO_GEN ${ARK_GEN}/merge_abc/protos_generated)
  file(GLOB PROTO_CC ${PROTO_GEN}/*.pb.cc)
  # Termux's protobuf (via descriptor.h) pulls in absl/log/log.h, which defines a one-argument LOG(severity) macro that
  # clashes with libpandabase's LOG(level, component). Each merge_abc source is compiled through a generated wrapper that
  # includes protobuf first, drops Abseil's LOG, then includes the unmodified OpenHarmony file.
  set(_mw "")
  foreach(_s ${MERGEABC_SOURCES})
    get_filename_component(_n ${_s} NAME)
    set(_wp ${CMAKE_BINARY_DIR}/ark/fe_wrappers/${_n})
    file(GENERATE OUTPUT ${_wp}
      CONTENT "#include <google/protobuf/descriptor.h>\n#ifdef LOG\n#undef LOG\n#endif\n#include \"${_s}\"\n")
    list(APPEND _mw ${_wp})
  endforeach()
  add_library(chromo_mergeabc_proto STATIC ${_mw} ${PROTO_CC})
  chromo_fe_target(chromo_mergeabc_proto)
  target_include_directories(chromo_mergeabc_proto PUBLIC ${ARK_FE}/merge_abc/src ${PROTO_GEN} ${ARK_FE}/es2panda ${ARK_FE}/es2panda/util)
  target_link_libraries(chromo_mergeabc_proto PUBLIC protobuf::libprotobuf)

  set(ES ${ARK_FE}/es2panda)
  # helpers.cpp defines Helpers::SetConstantLocalExportSlots unguarded, using panda::bytecodeopt::BytecodeAnalysisResults,
  # but only includes its header when ENABLE_BYTECODE_OPT is defined. Wrapper: include Chromo's stand-in header first.
  list(REMOVE_ITEM ES2PANDA_SOURCES ${ES}/util/helpers.cpp)
  file(GENERATE OUTPUT ${CMAKE_BINARY_DIR}/ark/fe_wrappers/es2panda_util_helpers.cpp
    CONTENT "#include \"${CMAKE_CURRENT_SOURCE_DIR}/compat/bytecodeopt_shim.h\"\n#include \"${ES}/util/helpers.cpp\"\n")
  add_library(chromo_es2panda_lib STATIC ${ES2PANDA_SOURCES} ${CMAKE_BINARY_DIR}/ark/fe_wrappers/es2panda_util_helpers.cpp)
  chromo_fe_target(chromo_es2panda_lib)
  target_include_directories(chromo_es2panda_lib PRIVATE ${ARK_GEN}/es2panda
    ${ES} ${ES}/binder ${ES}/util ${ES}/compiler/base ${ES}/compiler/core ${ES}/compiler/debugger ${ES}/compiler/function
    ${ES}/ir ${ES}/ir/base ${ES}/ir/expressions ${ES}/ir/module ${ES}/ir/statements ${ES}/ir/ts
    ${ES}/parser ${ES}/parser/context ${ES}/lexer ${ES}/lexer/token ${ES}/lexer/regexp ${ES}/typescript ${ES}/typescript/types
    ${ARK_FE}/merge_abc/src ${PROTO_GEN})
  add_dependencies(chromo_es2panda_lib chromo_mergeabc_proto)

  add_executable(es2abc ${ES}/aot/emitFiles.cpp ${ES}/aot/main.cpp ${ES}/aot/options.cpp ${ES}/aot/resolveDepsRelation.cpp)
  chromo_fe_target(es2abc)
  target_include_directories(es2abc PRIVATE ${ES}/aot ${ARK_GEN}/es2panda ${ES} ${ES}/util ${ARK_FE}/merge_abc/src ${PROTO_GEN})
  add_dependencies(es2abc chromo_es2panda_lib)
  target_link_libraries(es2abc PRIVATE
    $<TARGET_FILE:chromo_es2panda_lib> $<TARGET_FILE:chromo_mergeabc_proto> $<TARGET_FILE:chromo_arkabc2program> $<TARGET_FILE:chromo_arkoptions>
    $<TARGET_FILE:chromo_arkassembler> $<TARGET_FILE:chromo_arkfile> $<TARGET_FILE:chromo_arkziparchive>
    $<TARGET_FILE:chromo_minizip> $<TARGET_FILE:chromo_arkbase> $<TARGET_FILE:chromo_securec>
    protobuf::libprotobuf ${ICU_UC} ZLIB::ZLIB)
  set_target_properties(es2abc PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
else()
  message(STATUS "stage6 disabled: run scripts/gen-frontend.sh and scripts/extract-frontend-sources.sh (needs stage5)")
endif()
