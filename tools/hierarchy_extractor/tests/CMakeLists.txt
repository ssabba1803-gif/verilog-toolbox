set(HIER_TEST_SOURCES
  "TestHarness.h"
  "TestHarness.cpp"
  "test_basic.cpp"
  "test_gen_array.cpp"
  "test_headers_macro.cpp"
  "test_errors.cpp"
  "test_unconnected.cpp"
  "test_report.cpp"
  "test_syntax_report.cpp"
  "test_connect.cpp"
  "test_xlsx.cpp"
  "test_depth.cpp"
  "test_diag_korean.cpp"
  "r6_util.h"
  "test_corner_r6.cpp"
  "test_corner_r6b.cpp"
  "progress_util.h"
  "test_progress.cpp"
  "test_progress_cancel.cpp"
  "test_progress_cancel2.cpp"
  "test_top_candidates.cpp"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: hier_tests 빌드를 생략합니다")
  return()
endif()

add_executable(hier_tests ${HIER_TEST_SOURCES})
target_link_libraries(hier_tests PRIVATE hier_core toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(hier_tests PRIVATE
  HIER_CASES_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(hier_tests PRIVATE HIER_HAS_XLSXWRITER)
endif()
if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(hier_tests PRIVATE HIER_HAS_OPENXLSX_TEST)
  if(TARGET OpenXLSX)
    target_link_libraries(hier_tests PRIVATE OpenXLSX)
  elseif(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(hier_tests PRIVATE OpenXLSX::OpenXLSX)
  endif()
endif()
add_test(NAME hier_tests COMMAND hier_tests)

# QML 탭/스크롤 검증(헤드리스): GUI 모듈과 Qt Test가 있을 때만 붙인다.
if(TARGET hier_uiplugin AND TARGET hier_backend AND TARGET Qt6::Quick
   AND TARGET Qt6::Test)
  target_sources(hier_tests PRIVATE
    "test_hier_qml_tabs.cpp"
    "test_hier_signal_entry.cpp"
    "test_hier_notice.cpp"
    "hier_qml_util.h"
  )
  target_link_libraries(hier_tests PRIVATE hier_uiplugin hier_backend
                        Qt6::Test)
  target_compile_definitions(hier_tests PRIVATE HIER_TEST_HAS_GUI=1)
endif()
