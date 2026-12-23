cmake_minimum_required(VERSION 4.0.0)

project(
  ArchiveXL
  VERSION 1.29.4
  LANGUAGES CXX ASM_MASM
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(${PROJECT_NAME} SHARED)

target_compile_definitions(${PROJECT_NAME} PRIVATE
  WINVER=0x0601
  WIN32_LEAN_AND_MEAN
  NOMINMAX
  _DISABLE_EXTENDED_ALIGNED_STORAGE
)

target_compile_options(${PROJECT_NAME} PRIVATE
  /MP
  /GR-
  /EHsc
  /Zi
  /bigobj
  /utf-8

  $<$<CONFIG:Release>:/Ob2 /Gy>
  $<$<CONFIG:Debug>:/Od /Ob0 /RTC1>
)

target_link_options(${PROJECT_NAME} PRIVATE
  /DEBUG:FULL

  $<$<CONFIG:Release>:/INCREMENTAL:NO /OPT:REF /OPT:ICF>
)

target_include_directories(${PROJECT_NAME} PRIVATE
  lib
  src
  ${CMAKE_CURRENT_BINARY_DIR}/generated
)

file(GLOB_RECURSE PROJECT_SRC FOLLOW_SYMLINKS
  lib/*.cpp
  src/*.cpp
  src/*.asm
  ${CMAKE_CURRENT_BINARY_DIR}/generated/Version.rc
)

target_sources(${PROJECT_NAME} PRIVATE
  ${PROJECT_SRC}
)

target_precompile_headers(${PROJECT_NAME} PRIVATE
  src/pch.hpp
  ${CMAKE_CURRENT_BINARY_DIR}/generated/Project.hpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  Version
  User32
  WIL::WIL
  RED4ext::SDK
  float16_t::float16_t
  semver::semver
  nameof::nameof
  tsl::hopscotch_map
  spdlog::spdlog
  minhook::minhook
  yaml-cpp::yaml-cpp
)

set_target_properties(${PROJECT_NAME} PROPERTIES
  OUTPUT_NAME ${PROJECT_NAME}
)

string(TIMESTAMP BUILD_TIMESTAMP "%m%d%H")
string(TOUPPER "${CMAKE_BUILD_TYPE}" BUILD_PROFILE)

configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/build/config/Project.hpp.in"
  "${CMAKE_CURRENT_BINARY_DIR}/generated/Project.hpp"
)

configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/build/config/Version.rc.in"
  "${CMAKE_CURRENT_BINARY_DIR}/generated/Version.rc"
)

set_property(GLOBAL PROPERTY CTEST_TARGETS_ADDED 1)

include(FetchContent)

### RED4ext.SDK ###

option(RED4EXT_HEADER_ONLY "" ON)

add_subdirectory(vendor/RED4ext.SDK)

### fengwang/float16_t ###

FetchContent_Declare(
  float16_t
  GIT_REPOSITORY https://github.com/fengwang/float16_t.git
  GIT_TAG 11ffb18fb041a139a711abef0b4da8b3e40050dd
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(float16_t)

add_library(float16_t INTERFACE)
add_library(float16_t::float16_t ALIAS float16_t)

target_include_directories(float16_t INTERFACE
  ${float16_t_SOURCE_DIR}
)

### Neargye/nameof ###

FetchContent_Declare(
  nameof
  GIT_REPOSITORY https://github.com/Neargye/nameof.git
  GIT_TAG v0.10.2
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nameof)

### Neargye/semver ###

FetchContent_Declare(
  semver
  GIT_REPOSITORY https://github.com/Neargye/semver.git
  GIT_TAG v0.3.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(semver)

### Tessil/hopscotch-map ###

FetchContent_Declare(
  tsl-hopscotch-map
  GIT_REPOSITORY https://github.com/Tessil/hopscotch-map.git
  GIT_TAG v2.4.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(tsl-hopscotch-map)

### gabime/spdlog ###

option(SPDLOG_ENABLE_PCH "" ON)
option(SPDLOG_DISABLE_DEFAULT_LOGGER "" ON)
option(SPDLOG_USE_STD_FORMAT "" ON)

FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.17.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(spdlog)

### TsudaKageyu/minhook ###

FetchContent_Declare(
  minhook
  GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
  GIT_TAG v1.3.4
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(minhook)

add_library(minhook::minhook ALIAS minhook)

### microsoft/wil ###

option(WIL_BUILD_PACKAGING "" OFF)
option(WIL_BUILD_TESTS "" OFF)

FetchContent_Declare(
  WIL
  GIT_REPOSITORY https://github.com/microsoft/wil.git
  GIT_TAG v1.0.260126.7
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(WIL)

### jbeder/yaml-cpp ###

option(YAML_CPP_BUILD_CONTRIB "" OFF)
option(YAML_CPP_BUILD_TOOLS "" OFF)
option(YAML_BUILD_SHARED_LIBS "" OFF)

FetchContent_Declare(
  yaml-cpp
  GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
  GIT_TAG yaml-cpp-0.9.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(yaml-cpp)
