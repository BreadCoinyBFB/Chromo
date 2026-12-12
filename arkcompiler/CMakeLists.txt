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
  add_library(chromo_minizip STATIC ${ARK_ZLIB}/contrib/minizip/ioapi.c ${ARK_ZLIB}/contrib/minizip/unzip.c)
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
  add_library(chromo_arkruntime STATIC ${ECMA_SOURCES})
  target_include_directories(chromo_arkruntime PUBLIC ${ARK_ETS} ${ARK_ETS}/ecmascript/napi/include ${ARK_RC}/common_interfaces)
  # Transcribed from ark_jsruntime_common_config for target_os=="android", arm64, release, standalone.
  # NOT defined on purpose: EXCLUDE_C_INTERPRETER (keep the portable C interpreter; upstream Android-arm64 relies on
  # compiler-generated asm-interpreter stubs), ARK_HYBRID/PANDA_JS_ETS_HYBRID_MODE, USE_CMC_GC, ENABLE_HILOG, ENABLE_QOS.
  target_compile_definitions(chromo_arkruntime PUBLIC
    STANDALONE_MODE NEXT_OPTIMIZATION_MACRO LATEST_OPTIMIZATION_MACRO CMC_LCOV_EXCL USE_CMS_GC=0
    ANDROID_PLATFORM PANDA_TARGET_ANDROID PANDA_TARGET_UNIX PANDA_USE_FUTEX
    ARK_NOT_SUPPORT_INTL_GLOBAL ENABLE_COW_ARRAY NDEBUG)
  target_compile_options(chromo_arkruntime PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-funwind-tables -fasynchronous-unwind-tables -fno-rtti -std=c++17 -w
      -Wno-unknown-warning-option -Wno-c++11-narrowing -Wno-c++11-narrowing-const-reference
      -Wno-missing-template-arg-list-after-template-kw>)
  target_link_libraries(chromo_arkruntime PUBLIC chromo_arkfile)
else()
  message(STATUS "stage3 disabled: run scripts/extract-ecma-sources.sh (needs stage2 targets too)")
endif()
