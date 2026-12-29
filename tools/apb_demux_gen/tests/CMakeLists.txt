set(APB_DEMUX_TEST_SOURCES
  "dmx_test_util.h"
  "test_dmx_parse.cpp"
  "test_dmx_validate.cpp"
  "test_dmx_validate2.cpp"
  "test_dmx_generator.cpp"
  "test_dmx_stage.cpp"
  "test_dmx_diagram.cpp"
  "test_dmx_verify.cpp"
  "test_dmx_pr16.cpp"
  "test_dmx_pr16_verify.cpp"
  "test_dmx_dump.cpp"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: apb_demux_tests 빌드를 생략합니다")
  return()
endif()

add_executable(apb_demux_tests ${APB_DEMUX_TEST_SOURCES})
target_link_libraries(apb_demux_tests PRIVATE apb_demux_core toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(apb_demux_tests PRIVATE ADG_TEST_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(apb_demux_tests PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(apb_demux_tests PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(apb_demux_tests PRIVATE -include cstdint)
  endif()
endif()
add_test(NAME apb_demux_tests COMMAND apb_demux_tests)
