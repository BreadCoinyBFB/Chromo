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
  chromo/runtime/abc.cpp
  chromo/runtime/runtime.cpp)
target_include_directories(chromo PRIVATE include chromo)
target_link_libraries(chromo PRIVATE ZLIB::ZLIB)
target_compile_options(chromo PRIVATE -Wall -Wextra)
install(TARGETS chromo RUNTIME DESTINATION bin)
# NOTE: the Ark VM (ark_js_vm) is built separately by scripts/build-ark.sh (see docs/dependency-report.md).

option(CHROMO_BUILD_ARK "Build pinned OpenHarmony Ark components (see docs/dependency-report.md)" OFF)
if(CHROMO_BUILD_ARK)
  add_subdirectory(arkcompiler)
endif()
