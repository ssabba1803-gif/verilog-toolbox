set(ST_TEST_SOURCES
  "DemoGraph.h"
  "DemoGraph.cpp"
  "DemoEndpoints.cpp"
  "TestUtil.h"
  "TestGraphs.h"
  "TestFan.h"
  "LayoutCheck.h"
  "PptxUtil.h"
  "test_tracer.cpp"
  "test_tracer_roles.cpp"
  "test_tracer_chain.cpp"
  "test_svg.cpp"
  "test_svg_escape.cpp"
  "test_layout.cpp"
  "test_layout_labels.cpp"
  "test_layout_more.cpp"
  "test_pptx.cpp"
  "test_pptx_perf.cpp"
  "test_adapter.cpp"
  "test_adapter_trace.cpp"
  "test_corner_r6.cpp"
  "r6_fixture.h"
  "test_corner_r6b.cpp"
  "test_corner_r6c.cpp"
  "test_corner_r6d.cpp"
  "test_code_index.cpp"
  "test_code_index_more.cpp"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: st_tests 빌드를 생략합니다")
  return()
endif()

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/st_out")
add_executable(st_tests ${ST_TEST_SOURCES})
target_link_libraries(st_tests PRIVATE st_core ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(st_tests PRIVATE
  ST_OUT_DIR="${CMAKE_CURRENT_BINARY_DIR}/st_out"
  ST_CASES_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
add_test(NAME st_tests COMMAND st_tests)

# 헤드리스 Qt Test: QML 렌더링 없이 PortExt·Signal Tracer·Hierarchy 백엔드 점검.
if(TARGET Qt6::Test AND TARGET vpe_backend AND TARGET st_backend
   AND TARGET hier_backend)
  add_executable(qt_backend_tests
    "backend_qt_tests.h"
    "test_backend_vpe_qt.cpp"
    "test_backend_vpe_folder_qt.cpp"
    "test_backend_vpe_filter_qt.cpp"
    "test_backend_vpe_check_qt.cpp"
    "test_backend_vpe_snippet_qt.cpp"
    "test_backend_hier_st_qt.cpp"
    "test_backend_st_export_qt.cpp"
    "test_backend_st_korean_qt.cpp"
  )
  target_link_libraries(qt_backend_tests PRIVATE vpe_backend st_backend
                        hier_backend toolbox_shared Qt6::Test Qt6::Core)
  add_test(NAME qt_backend_tests COMMAND qt_backend_tests)
endif()

# QML [← Hier Tree] 버튼 검증(헤드리스): GUI 모듈과 Qt Test가 있을 때만 붙인다.
if(TARGET st_uiplugin AND TARGET st_backend AND TARGET hier_backend
   AND TARGET Qt6::Quick AND TARGET Qt6::Test)
  target_sources(st_tests PRIVATE
    "test_st_qml_back.cpp"
    "st_qml_util.h"
  )
  target_link_libraries(st_tests PRIVATE st_uiplugin st_backend hier_backend
                        Qt6::Test)
  target_compile_definitions(st_tests PRIVATE ST_TEST_HAS_GUI=1)
endif()
