set(TOP_TEST_SOURCES
  "test_util.h"
  "test_filenames.cpp"
  "test_row_rules.cpp"
  "test_const_literal.cpp"
  "test_row_fields.cpp"
  "test_conn_rules.cpp"
  "test_conn_types.cpp"
  "test_generator.cpp"
  "test_generator_extra.cpp"
  "test_svg.cpp"
  "test_depsel_diagram.cpp"
  "test_depsel_v2_util.h"
  "test_depsel_v2_fix.h"
  "test_depsel_v2.cpp"
  "test_depsel_v2_route.cpp"
  "test_depsel_v2_polish.cpp"
  "test_depsel_v2_more.cpp"
  "test_depsel_v2_dense.cpp"
  "test_depsel_de_match.cpp"
  "test_top_folder_name.cpp"
  "test_notice.cpp"
  "test_stub.cpp"
  "test_clock_lint.cpp"
  "test_constraints.cpp"
  "test_row_cap.cpp"
  "test_r3_edges.cpp"
  "test_r3_svg.cpp"
  "test_stress_r4.cpp"
  "test_reader_xlsx.cpp"
  "test_compat_legacy.cpp"
  "test_save.cpp"
  "test_integration.cpp"
  "test_attack_rules.cpp"
  "test_attack_names.cpp"
  "test_attack_module_signal.cpp"
  "test_attack_xlsx.cpp"
  "test_attack_xlsx2.cpp"
  "test_lint_dump.cpp"
  "test_lint_dump_slices.cpp"
  "test_lint_dump_concat.cpp"
  "test_parser_edges.cpp"
  "test_instances.cpp"
  "test_instances_number.cpp"
  "test_instances_rules.cpp"
  "test_instances_clash.cpp"
  "test_instances_xlsx.cpp"
  "test_slices_syntax.cpp"
  "test_slices_widths.cpp"
  "test_slices_coverage.cpp"
  "test_slices_ports.cpp"
  "test_multi_slices.cpp"
  "fpga_util.h"
  "test_fpga_code.cpp"
  "test_fpga_sim.cpp"
  "test_row_edits.cpp"
  "test_row_edits_apply.cpp"
  "test_excel_save.cpp"
  "test_excel_guard.cpp"
  "test_excel_copy_readonly.cpp"
  "test_workdir.cpp"
  "test_ascii_temp.cpp"
  "inst_util.h"
  "test_corner_r6.cpp"
  "test_corner_r6b.cpp"
  "test_corner_r6c.cpp"
  "test_concat_build.cpp"
  "test_concat_build2.cpp"
  "test_concat_build3.cpp"
  "test_concat_build4.cpp"
  "concat_build_util.h"
  "test_concat_roundtrip.cpp"
  "test_concat_undecomposable.cpp"
  "test_verilog_literal.cpp"
  "xlsx_make_util.h"
  "lint_dump_util.h"
  "verify_test_util.h"
  "verify_fixture.h"
  "test_verify_stub.cpp"
  "test_verify_l1.cpp"
  "test_verify_mut1.cpp"
  "test_verify_mut2.cpp"
  "test_verify_perf.cpp"
  "test_verify_external.cpp"
  "test_sim_tools.cpp"
  "verify_l2_fixture.h"
  "test_l2_tb.cpp"
  "test_l2_sim.cpp"
  "test_l2_mut.cpp"
  "test_top_cli_parse.cpp"
  "test_top_cli_run.cpp"
  "test_top_cli_l2.cpp"
  "test_top_cli_process.cpp"
  "test_pipeline.cpp"
  "test_pipeline_gui.cpp"
  "top_cli_util.h"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: top_tests 빌드를 생략합니다")
  return()
endif()

add_executable(top_tests ${TOP_TEST_SOURCES})
target_link_libraries(top_tests PRIVATE top_core top_verify toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(top_tests PRIVATE
  TOP_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)
if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(top_tests PRIVATE TOP_HAS_OPENXLSX_TEST)
  if(TARGET OpenXLSX)
    target_link_libraries(top_tests PRIVATE OpenXLSX)
  elseif(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(top_tests PRIVATE OpenXLSX::OpenXLSX)
  endif()
endif()
if(TARGET top_uiplugin AND TARGET top_backend AND TARGET Qt6::Quick)
  target_sources(top_tests PRIVATE
    "verify_gui_util.h"
    "test_verify_ctrl.cpp"
    "test_verify_ext_ctrl.cpp"
    "test_verify_qml.cpp"
    "test_diagram_zoom.cpp"
  )
  target_link_libraries(top_tests PRIVATE top_uiplugin top_backend Qt6::Quick)
  target_compile_definitions(top_tests PRIVATE TOP_TEST_HAS_GUI=1)
endif()
if(TARGET top_cli)
  target_compile_definitions(top_tests PRIVATE TOP_CLI_AVAILABLE)
endif()
add_test(NAME top_tests COMMAND top_tests)
