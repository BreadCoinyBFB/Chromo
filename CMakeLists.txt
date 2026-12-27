cmake_minimum_required(VERSION 3.16)
project(chromo LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(ZLIB REQUIRED)

add_executable(chromo
  chromo/core/main.cpp
  chromo/hap/zip.cpp
  chromo/hap/json5.cpp
  chromo/hap/hap.cpp
  chromo/hap/resource_index.cpp
  chromo/runtime/abc.cpp
  chromo/runtime/runtime.cpp
  chromo/runtime/ark_engine.cpp
  chromo/runtime/ark_runtime.cpp
  chromo/runtime/ark_embed.cpp
  chromo/runtime/ark_native_bridge.cpp
  chromo/runtime/hap_ark_session.cpp
  chromo/runtime/ark_lifecycle_invoker.cpp
  chromo/runtime/ark_vm.cpp
  chromo/runtime/api_registry.cpp
  chromo/runtime/api_compat.cpp
  chromo/runtime/lifecycle.cpp
  chromo/runtime/ability_api.cpp
  chromo/runtime/resource_manager_api.cpp
  chromo/runtime/hilog_api.cpp
  chromo/runtime/window_api.cpp
  chromo/runtime/surface.cpp
  chromo/runtime/ui.cpp
  chromo/runtime/arkui.cpp
  chromo/runtime/calc_demo.cpp
  chromo/runtime/vnc.cpp)
target_include_directories(chromo PRIVATE include chromo)
# Added only when present, so a tree without these overlays still configures.
foreach(_optional framework_runtime ark_lifecycle_dispatcher ark_framework_values ace_platform_port ace_platform_adapter ace_runtime_bootstrap)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/chromo/runtime/${_optional}.cpp")
    target_sources(chromo PRIVATE chromo/runtime/${_optional}.cpp)
  endif()
endforeach()
target_link_libraries(chromo PRIVATE ZLIB::ZLIB ${CMAKE_DL_LIBS})
target_compile_options(chromo PRIVATE -Wall -Wextra)

# Chromo application sources use C++ exceptions. The upstream Ark runtime and
# third-party sources retain their own -fno-exceptions configuration; do not
# let the Ark interface target's compile options leak into Chromo's handlers.
file(GLOB_RECURSE CHROMO_CPP_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/chromo/*.cpp"
)
set_source_files_properties(
  ${CHROMO_CPP_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-fexceptions"
)
install(TARGETS chromo RUNTIME DESTINATION bin)
# NOTE: the Ark VM (ark_js_vm) is built separately by scripts/build-ark.sh (see docs/dependency-report.md).

option(CHROMO_BUILD_ARK "Build pinned OpenHarmony Ark components (see docs/dependency-report.md)" OFF)
if(CHROMO_BUILD_ARK)
  add_subdirectory(arkcompiler)
  if(TARGET chromo_arkruntime)
    target_link_libraries(chromo PRIVATE chromo_arkruntime)
    target_compile_definitions(chromo PRIVATE CHROMO_HAS_EMBEDDED_ARK=1)
    target_include_directories(chromo PRIVATE
      ${CMAKE_SOURCE_DIR}/third_party/arkcompiler_ets_runtime
      ${CMAKE_SOURCE_DIR}/third_party/arkcompiler_ets_runtime/ecmascript/napi/include)
  else()
    message(FATAL_ERROR "CHROMO_BUILD_ARK=ON but chromo_arkruntime was not generated; refusing a non-embedded build")
  endif()
endif()

# M17.9: link only the genuine pinned Ace shared objects produced and verified
# by scripts/m17.9-ace-build-link.py. The compatibility renderer is never a fallback.
option(CHROMO_ENABLE_ACE_ENGINE "Link verified upstream OpenHarmony Ace Engine artifacts" OFF)
set(CHROMO_ACE_ROOT "${CMAKE_SOURCE_DIR}/third_party/arkui_ace_engine" CACHE PATH "Pinned OpenHarmony Ace Engine source root")
set(CHROMO_ACE_LINK_MANIFEST "${CMAKE_BINARY_DIR}/ace-link/ace-artifacts.cmake" CACHE FILEPATH "M17.9 verified Ace imported-target manifest")
if(CHROMO_ENABLE_ACE_ENGINE)
  foreach(_ace_required
      "${CHROMO_ACE_ROOT}/BUILD.gn"
      "${CHROMO_ACE_ROOT}/frameworks/core/pipeline_ng/pipeline_context.h"
      "${CHROMO_ACE_ROOT}/frameworks/core/components_ng/base/frame_node.h"
      "${CHROMO_ACE_ROOT}/frameworks/bridge/declarative_frontend")
    if(NOT EXISTS "${_ace_required}")
      message(FATAL_ERROR "CHROMO_ENABLE_ACE_ENGINE=ON but Ace Engine source is incomplete (${_ace_required}); restore the exact pinned source first.")
    endif()
  endforeach()
  if(NOT EXISTS "${CHROMO_ACE_LINK_MANIFEST}")
    message(FATAL_ERROR "CHROMO_ENABLE_ACE_ENGINE=ON requires the M17.9 verified artifact manifest (${CHROMO_ACE_LINK_MANIFEST}). Run scripts/m17.9-ace-build-link.py --execute first. No compatibility-renderer fallback is allowed.")
  endif()
  include("${CHROMO_ACE_LINK_MANIFEST}")
  if(NOT CHROMO_ACE_IMPORTED_TARGETS)
    message(FATAL_ERROR "M17.9 Ace manifest contains no imported libraries; refusing an empty Ace link.")
  endif()
  message(STATUS "M17.9: linking verified upstream Ace libraries: ${CHROMO_ACE_IMPORTED_TARGETS}")
endif()
