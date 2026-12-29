cmake_minimum_required(VERSION 3.24)
project(verilog_toolbox VERSION 1.0.0 LANGUAGES CXX)

# Windows 아이콘 리소스(.rc) 컴파일 언어. 다른 OS에서는 RC 언어를 쓰지 않는다.
if(WIN32)
  enable_language(RC)
endif()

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
# 프로젝트 자체 타깃에만 적용한다(third_party/ 제외). 로컬 기본값은 OFF.
option(VT_UNITY_BUILD "Enable CMake unity build for project targets" OFF)
option(VT_WARNINGS_AS_ERRORS "Treat warnings as errors in project targets" OFF)
option(VT_MSVC_SCCACHE "Use sccache via cl.exe shim on Visual Studio generator" OFF)

# Visual Studio 생성기는 CMAKE_CXX_COMPILER_LAUNCHER를 쓰지 않아 cl.exe 셰임을
# 만든다. sccache가 없으면 조용히 넘어간다(안전한 폴백).
if(MSVC AND VT_MSVC_SCCACHE)
  find_program(SCCACHE_EXECUTABLE sccache)
  if(SCCACHE_EXECUTABLE)
    file(CREATE_LINK "${SCCACHE_EXECUTABLE}" "${CMAKE_BINARY_DIR}/cl.exe"
         SYMBOLIC COPY_ON_ERROR)
    # TrackFileAccess/UseMultiToolTask는 넣지 않는다: MSBuild 커스텀 빌드의
    # VCEnd 배치 오류(MSB8066)를 일으킬 수 있어 sccache에 필요 없다.
    list(APPEND CMAKE_VS_GLOBALS
      "CLToolExe=cl.exe"
      "CLToolPath=${CMAKE_BINARY_DIR}")
  endif()
endif()

# Qt Core만 항상 필요. GUI는 Quick, QML import용 선택 모듈(Controls/Dialogs).
# 네트워크/원격 전송 모듈은 링크하지 않는다.
find_package(Qt6 6.5 REQUIRED COMPONENTS Core)
if(TOOLBOX_BUILD_GUI)
  find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
  find_package(Qt6 6.5 QUIET COMPONENTS Svg QuickControls2 QuickDialogs2)
endif()
if(TOOLBOX_BUILD_TESTS)
  find_package(Qt6 6.5 QUIET COMPONENTS Test)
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
  # slang 기본값은 mimalloc 전역 operator new/delete 덮어쓰기다. Qt/OpenXLSX와
  # 같은 실행 파일에 섞이면 Windows 에서 서로 다른 힙을 넘겨받아 해제 시
  # 접근 위반이 나므로 표준 CRT 할당자를 쓰게 한다.
  set(SLANG_USE_MIMALLOC OFF CACHE BOOL "" FORCE)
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
  # template 키워드를 붙인 코드는 MSVC에서 /permissive로도 C2187 오류가 난다.
  # 반입 원본이 패치되지 않았으면 구성 시점에 그 키워드만 제거한다.
  if(MSVC)
    set(_ox_name "XLSheet")
    set(_ox_ext ".hpp")
    set(_ox_sheet "${TOOLBOX_DEPS_DIR}/OpenXLSX/OpenXLSX/headers/${_ox_name}${_ox_ext}")
    if(EXISTS "${_ox_sheet}")
      file(READ "${_ox_sheet}" _ox_text)
      string(FIND "${_ox_text}" ".template " _ox_pos)
      if(NOT _ox_pos EQUAL -1)
        string(REPLACE "query.template " "query." _ox_text "${_ox_text}")
        string(REPLACE ").template result<" ").result<" _ox_text "${_ox_text}")
        file(WRITE "${_ox_sheet}" "${_ox_text}")
        message(STATUS "OpenXLSX XLSheet.hpp: MSVC C2187 회피 패치 적용")
      endif()
    endif()
  endif()
  # OpenXLSX 헤더의 MSVC 전용 #pragma warning 경고를 시스템 헤더로 덮는다.
  if(TARGET OpenXLSX)
    set_target_properties(OpenXLSX PROPERTIES SYSTEM TRUE)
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

# 프로젝트 타깃이 shared/ 헤더를 직접 include할 수 있게 한다(third_party 제외).
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/shared")

# --- Unity 빌드는 third_party/ 다음에 켠다. 의존성 타깃에는 적용하지 않는다 ---
if(VT_UNITY_BUILD)
  set(CMAKE_UNITY_BUILD ON)
  set(CMAKE_UNITY_BUILD_BATCH_SIZE 8)
endif()

add_subdirectory(shared)
add_subdirectory(tools/port_extractor)
add_subdirectory(tools/apb_reg_generator)
add_subdirectory(tools/apb_demux_gen)
add_subdirectory(tools/top_builder)
add_subdirectory(tools/tb_generator)
add_subdirectory(tools/mem_wrapper)
add_subdirectory(tools/hierarchy_extractor)
add_subdirectory(tools/signal_tracer)
if(TOOLBOX_BUILD_GUI)
  add_subdirectory(shell)
endif()

# 테스트 실행 파일은 파일별 익명 헬퍼 이름이 겹칠 수 있어 Unity로 묶지 않는다.
if(VT_UNITY_BUILD)
  set(_vt_no_unity_tests apb_tests apb_demux_tests top_tests tb_tests mem_tests
    hier_tests st_tests vpe_tests qt_backend_tests)
  foreach(t IN LISTS _vt_no_unity_tests)
    if(TARGET ${t})
      set_target_properties(${t} PROPERTIES UNITY_BUILD FALSE)
    endif()
  endforeach()
endif()

# --- 경고를 오류로: 프로젝트 소유 타깃에만 적용한다(third_party/ 금지) ---
if(VT_WARNINGS_AS_ERRORS)
  set(_vt_werror_targets
    toolbox_shared
    vpe_core vpe_cli vpe_tests vpe_backend
    apb_core apb_backend apb_tests
    apb_demux_core apb_demux_backend apb_demux_tests
    top_core top_verify top_backend top_tests top_cli
    tb_core tb_backend tb_tests
    mem_core mem_backend mem_tests
    hier_core hier_backend hier_tests
    st_core st_backend st_tests
    qt_backend_tests
    verilog_toolbox toolbox_launcher
  )
  foreach(t IN LISTS _vt_werror_targets)
    if(TARGET ${t})
      if(MSVC)
        target_compile_options(${t} PRIVATE /WX /external:anglebrackets
                               /external:W0)
      else()
        target_compile_options(${t} PRIVATE -Werror)
      endif()
      if(MSVC AND t STREQUAL "verilog_toolbox")
        # qmlcachegen 생성 코드(C4459)와 그 안에서 만난 Qt 헤더의 C4702만 막는다.
        target_compile_options(${t} PRIVATE /wd4459 /wd4702)
      endif()
    endif()
  endforeach()
endif()
