set(VPE_TEST_SOURCES
  "test_reader.cpp"
  "test_input_preparer.cpp"
  "test_expr_width.cpp"
  "test_width_columns.cpp"
  "test_width_symbolic.cpp"
  "test_verilog_policy.cpp"
  "test_preflight_ports.cpp"
  "test_preflight_r3.cpp"
  "test_comments_selector.cpp"
  "test_validator.cpp"
  "test_diff.cpp"
  "test_export_text.cpp"
  "test_excel_columns.cpp"
  "test_clipboard_html.cpp"
  "test_file_guard.cpp"
  "test_pipeline.cpp"
  "test_pipeline_children.cpp"
  "test_save.cpp"
  "test_save_new.cpp"
  "test_expected.cpp"
  "test_cli_options.cpp"
  "test_source_scan.cpp"
  "test_previous_cap.cpp"
  "test_cli_hostile.cpp"
  "test_attack_inproc.cpp"
  "test_diag_scale.cpp"
  "test_folder_scan.cpp"
  "test_folder_batch.cpp"
  "test_sidebar_order.cpp"
  "test_block_diagram.cpp"
  "test_block_diagram_deco.cpp"
  "test_block_diagram_more.cpp"
  "test_sidebar_default.cpp"
  "test_realworld_include.cpp"
  "test_realworld_missing.cpp"
  "test_realworld_syntax.cpp"
  "test_realworld_winpath.cpp"
  "test_port_diag_policy.cpp"
  "test_port_diag_keep.cpp"
  "test_port_diag_batch.cpp"
  "test_folder_batch_detail.cpp"
  "test_top_link.cpp"
  "test_top_link_concat.cpp"
  "test_top_link_concat2.cpp"
  "test_top_link_concat3.cpp"
  "test_top_link_concat4.cpp"
  "test_top_link_always_head.cpp"
  "test_top_link_literal.cpp"
  "top_link_concat_util.h"
  "test_top_link_logic.cpp"
  "test_top_link_logic2.cpp"
  "test_top_link_logic3.cpp"
  "test_top_link_missing.cpp"
  "test_top_link_export.cpp"
  "test_top_link_concat_export.cpp"
  "test_top_link_edge.cpp"
  "test_top_link_wire.cpp"
  "test_top_link_wire_slice.cpp"
  "test_top_link_save.cpp"
  "test_top_link_cli.cpp"
  "test_folder_top_plan.cpp"
  "test_auto_top_detect.cpp"
  "test_folder_top_batch.cpp"
  "top_link_wire_fixture.h"
  "top_link_util.h"
  "top_link_fixture.h"
  "cli_run_util.h"
  "../cli/CliOptions.cpp"
  "../cli/CliOut.cpp"
  "../../../shell/ToolRegistry.h"
  "../../../shell/ToolRegistry.cpp"
  "../../../shell/ToolSetup.h"
  "../../../shell/ToolSetup.cpp"
  "fixture_util.h"
  "fake_frontend.h"
  "realworld_util.h"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: vpe_tests 빌드를 생략합니다")
  return()
endif()

add_executable(vpe_tests ${VPE_TEST_SOURCES})
target_link_libraries(vpe_tests PRIVATE vpe_core Qt6::Core
                      ${TOOLBOX_GTEST_TARGETS})
# VPE_SOURCE_DIR은 tools/port_extractor/ — 저장소 정책 테스트가 이 도구 트리만
# 검사하도록 좁힌다(통합 저장소 문서에는 다른 도구의 금지 토큰 언급이 있다).
target_compile_definitions(vpe_tests PRIVATE
  VPE_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
  VPE_EXPECTED_DIR="${CMAKE_CURRENT_SOURCE_DIR}/expected"
  VPE_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/.."
)
if(TARGET vpe_cli)
  target_compile_definitions(vpe_tests PRIVATE VPE_CLI_AVAILABLE)
endif()
add_test(NAME vpe_tests COMMAND vpe_tests)
