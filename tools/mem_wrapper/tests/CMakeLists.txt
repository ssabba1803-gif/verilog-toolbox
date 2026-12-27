set(MEM_TEST_SOURCES
  "mem_test_util.h"
  "mem_designs.h"
  "lint_dump_util.h"
  "test_mem_roles.cpp"
  "test_mem_init.cpp"
  "test_mem_init2.cpp"
  "test_mem_config.cpp"
  "test_mem_config2.cpp"
  "test_mem_ports.cpp"
  "test_mem_ports2.cpp"
  "test_mem_build.cpp"
  "test_mem_gen.cpp"
  "test_mem_gen2.cpp"
  "test_mem_tcl.cpp"
  "test_mem_xlsx.cpp"
  "test_mem_xlsx2.cpp"
  "test_lint_dump.cpp"
  "test_corner_r6.cpp"
  "test_corner_r6b.cpp"
  "test_corner_r6c.cpp"
)

if(NOT TOOLBOX_GTEST_TARGETS)
  message(WARNING "GoogleTest 없음: mem_tests 빌드를 생략합니다")
  return()
endif()

add_executable(mem_tests ${MEM_TEST_SOURCES})
target_link_libraries(mem_tests PRIVATE mem_core toolbox_shared
                      ${TOOLBOX_GTEST_TARGETS})
target_compile_definitions(mem_tests PRIVATE
  MEM_FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)
if(TOOLBOX_HAS_OPENXLSX AND TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(mem_tests PRIVATE MEM_HAS_XLSX_TEST)
endif()
add_test(NAME mem_tests COMMAND mem_tests)
