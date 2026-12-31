set(STUB_TEST_SOURCES
  "test_stub_parse.cpp"
  "test_stub_classify.cpp"
  "test_stub_gen.cpp"
  "test_stub_override.cpp"
  "test_stub_lint_dump.cpp"
  "test_stub_edges.cpp"
  "test_stub_edges2.cpp"
  "stub_test_util.h"
  "lint_dump_util.h"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: stub_tests 빌드를 생략합니다")
  return()
endif()

add_executable(stub_tests ${STUB_TEST_SOURCES})
target_link_libraries(stub_tests PRIVATE stub_core toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(stub_tests PRIVATE
  STUB_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)
if(TARGET stub_uiplugin AND TARGET stub_backend AND TARGET Qt6::Quick)
  target_sources(stub_tests PRIVATE
    "test_stub_ctrl.cpp"
    "test_stub_notice.cpp"
    "test_stub_qml.cpp"
    "stub_gui_util.h"
  )
  target_link_libraries(stub_tests PRIVATE stub_uiplugin stub_backend
                        Qt6::Quick)
  target_compile_definitions(stub_tests PRIVATE STUB_TEST_HAS_GUI=1)
endif()
add_test(NAME stub_tests COMMAND stub_tests)
