set(BYPASS_TEST_SOURCES
  "lint_dump_util.h"
  "lint_designs.h"
  "bypass_test_util.h"
  "bypass_top_util.h"
  "test_bypass_core.cpp"
  "test_bypass_const.cpp"
  "test_bypass_rules.cpp"
  "test_bypass_gen.cpp"
  "test_bypass_xlsx.cpp"
  "test_bypass_xlsx_bad.cpp"
  "test_bypass_verilog.cpp"
  "test_bypass_top.cpp"
  "test_bypass_top_extra.cpp"
  "test_lint_dump.cpp"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: bypass_tests 빌드를 생략합니다")
  return()
endif()

add_executable(bypass_tests ${BYPASS_TEST_SOURCES})
target_link_libraries(bypass_tests PRIVATE bypass_core top_core toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(bypass_tests PRIVATE
  BP_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
  TOP_FIXTURE_DIR="${CMAKE_SOURCE_DIR}/tools/top_builder/tests/fixtures"
)
add_test(NAME bypass_tests COMMAND bypass_tests)
