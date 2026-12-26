cmake_minimum_required(VERSION 3.24)
project(verilog_toolbox VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# 경량 Release 빌드: 불필요한 함수/섹션 제거와 링크 최적화로 크기를 줄인다.
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  if(MSVC)
    add_compile_options(/O2 /Gy /Gw)
    add_link_options(/OPT:REF /OPT:ICF)
  else()
    add_compile_options(-ffunction-sections -fdata-sections)
    add_link_options(-Wl,--gc-sections)
  endif()
endif()

set(TOOLBOX_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
    CACHE PATH "Vendored offline dependency sources")
option(TOOLBOX_BUILD_TESTS "Build GoogleTest suites" ON)
option(TOOLBOX_BUILD_GUI "Build the Qt Quick toolbox shell" ON)
option(TOOLBOX_BUILD_CLI "Build the port_extract CLI" ON)

# Qt Core만 항상 필요. GUI는 Quick, QML import용 선택 모듈(Controls/Dialogs).
# 네트워크/원격 전송 모듈은 링크하지 않는다.
find_package(Qt6 6.5 REQUIRED COMPONENTS Core)
if(TOOLBOX_BUILD_GUI)
  find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
  find_package(Qt6 6.5 QUIET COMPONENTS QuickControls2 QuickDialogs2)
endif()

if(MSVC)
  add_compile_options(/utf-8 /W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --- 오프라인 반입 의존성: 통합 루트에서 딱 한 번만 로드한다 ---
set(TOOLBOX_HAS_SLANG FALSE)
set(TOOLBOX_HAS_XLSXWRITER FALSE)
set(TOOLBOX_HAS_OPENXLSX FALSE)
set(TOOLBOX_GTEST_TARGETS "")

if(EXISTS "${TOOLBOX_DEPS_DIR}/slang/CMakeLists.txt")
  add_subdirectory("${TOOLBOX_DEPS_DIR}/slang"
                   "${CMAKE_BINARY_DIR}/deps/slang" EXCLUDE_FROM_ALL)
  set(TOOLBOX_HAS_SLANG TRUE)
else()
  message(STATUS "slang 미반입: SlangFrontend 스텁으로 빌드")
endif()

if(EXISTS "${TOOLBOX_DEPS_DIR}/libxlsxwriter/CMakeLists.txt")
  add_subdirectory("${TOOLBOX_DEPS_DIR}/libxlsxwriter"
                   "${CMAKE_BINARY_DIR}/deps/libxlsxwriter" EXCLUDE_FROM_ALL)
  set(TOOLBOX_HAS_XLSXWRITER TRUE)
else()
  message(STATUS "libxlsxwriter 미반입: Excel 쓰기 스텁으로 빌드")
endif()

if(EXISTS "${TOOLBOX_DEPS_DIR}/OpenXLSX/CMakeLists.txt")
  add_subdirectory("${TOOLBOX_DEPS_DIR}/OpenXLSX"
                   "${CMAKE_BINARY_DIR}/deps/OpenXLSX" EXCLUDE_FROM_ALL)
  # OpenXLSX v0.3.2는 GCC 13/Clang에서 <cstdint> 누락으로 컴파일되지 않는다.
  # OpenXLSX 자체와 OpenXLSX.hpp를 include하는 코어 타깃 모두 강제 포함한다.
  # (clang-cl은 MSVC STL이라 불필요하고 -include 옵션 형식도 다르므로 제외.)
  set(TOOLBOX_NEEDS_CSTDINT_FIX FALSE)
  if(TARGET OpenXLSX AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT MSVC)
    target_compile_options(OpenXLSX PRIVATE -include cstdint)
    set(TOOLBOX_NEEDS_CSTDINT_FIX TRUE)
  endif()
  # OpenXLSX v0.3.2 XLSheet.hpp의 `query.template setParam(...)`처럼 비종속 이름에
  # template 키워드를 붙인 코드가 MSVC /permissive-에서 C2187로 실패한다.
  # OpenXLSX 타깃과 이 헤더를 포함하는 코어 타깃만 /permissive로 완화한다.
  set(TOOLBOX_NEEDS_PERMISSIVE_FIX FALSE)
  if(TARGET OpenXLSX AND MSVC)
    target_compile_options(OpenXLSX PRIVATE /permissive)
    set(TOOLBOX_NEEDS_PERMISSIVE_FIX TRUE)
  endif()
  set(TOOLBOX_HAS_OPENXLSX TRUE)
else()
  message(STATUS "OpenXLSX 미반입: Excel 읽기 스텁으로 빌드")
endif()

find_package(GTest QUIET)
if(GTest_FOUND)
  set(TOOLBOX_GTEST_TARGETS GTest::gtest GTest::gtest_main)
elseif(EXISTS "${TOOLBOX_DEPS_DIR}/googletest/CMakeLists.txt")
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  add_subdirectory("${TOOLBOX_DEPS_DIR}/googletest"
                   "${CMAKE_BINARY_DIR}/deps/googletest" EXCLUDE_FROM_ALL)
  set(TOOLBOX_GTEST_TARGETS gtest gtest_main)
else()
  message(STATUS "GoogleTest 미반입: 테스트 빌드를 생략합니다")
endif()

if(TOOLBOX_BUILD_TESTS)
  enable_testing()
endif()

add_subdirectory(shared)
add_subdirectory(tools/port_extractor)
add_subdirectory(tools/apb_reg_generator)
if(TOOLBOX_BUILD_GUI)
  add_subdirectory(shell)
endif()
