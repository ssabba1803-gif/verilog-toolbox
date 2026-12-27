set(APB_TEST_SOURCES
  "test_parser.cpp"
  "test_validator.cpp"
  "test_generator.cpp"
  "test_generator_extra.cpp"
  "test_generator_reg.cpp"
  "test_validation_extra.cpp"
  "test_reg_rules.cpp"
  "test_review_rtl.cpp"
  "test_review_files.cpp"
  "test_attack_apb.cpp"
  "test_attack_apb_rtl.cpp"
  "test_lint_dump.cpp"
  "test_lint_dump_edge.cpp"
  "test_c_header.cpp"
  "test_c_header_ident.cpp"
  "test_sim_tb.cpp"
  "test_spec_doc.cpp"
  "test_escape_r3.cpp"
  "test_readable_path.cpp"
  "test_sheet_cap.cpp"
  "test_sheet_reader_r5.cpp"
  "test_access_rules.cpp"
  "test_access_export.cpp"
  "test_map_diff.cpp"
  "apb_attack_util.h"
  "lint_dump_util.h"
  "test_util.h"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: apb_tests 빌드를 생략합니다")
  return()
endif()

add_executable(apb_tests ${APB_TEST_SOURCES})
target_link_libraries(apb_tests PRIVATE apb_core ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(apb_tests PRIVATE
  APB_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)
if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(apb_tests PRIVATE APB_HAS_OPENXLSX_TEST)
endif()
add_test(NAME apb_tests COMMAND apb_tests)
