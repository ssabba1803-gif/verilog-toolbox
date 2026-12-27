set(TB_TEST_SOURCES
  "test_tb_gen.cpp"
  "test_tb_parser.cpp"
  "test_lint_dump.cpp"
  "lint_dump_util.h"
  "test_corner_r6.cpp"
  "test_corner_r6b.cpp"
  "r6_tb_util.h"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: tb_tests 빌드를 생략합니다")
  return()
endif()

add_executable(tb_tests ${TB_TEST_SOURCES})
target_link_libraries(tb_tests PRIVATE tb_core toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(tb_tests PRIVATE
  TB_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)
add_test(NAME tb_tests COMMAND tb_tests)
