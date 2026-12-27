set(TB_CORE_SOURCES
  "types/TbTypes.h"
  "parser/TbVpeParser.h"
  "parser/TbVpeParser.cpp"
  "parser/TbSehProbe.h"
  "parser/TbSehProbe.cpp"
  "parser/TbPortDepth.h"
  "parser/TbPortDepth.cpp"
  "parser/TbXlsxCells.h"
  "parser/TbXlsxCells.cpp"
  "parser/TbXlsxParser.h"
  "parser/TbXlsxInternal.h"
  "parser/TbXlsxRead.cpp"
  "parser/TbXlsxParser.cpp"
  "generator/TbGenInternal.h"
  "generator/TbGenDetect.cpp"
  "generator/TbGenText.cpp"
  "generator/TbGenTasks.cpp"
  "generator/TbGenerator.h"
  "generator/TbGenerator.cpp"
)

add_library(tb_core STATIC ${TB_CORE_SOURCES})
target_include_directories(tb_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tb_core PUBLIC Qt6::Core toolbox_shared vpe_core)

if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(tb_core PRIVATE TG_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(tb_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(tb_core PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(tb_core PRIVATE -include cstdint)
  endif()
endif()
