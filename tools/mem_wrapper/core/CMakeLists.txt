set(MEM_CORE_SOURCES
  "types/MemTypes.h"
  "types/MemError.cpp"
  "parser/TextCheck.h"
  "parser/TextCheck.cpp"
  "parser/InitFile.h"
  "parser/InitInternal.h"
  "parser/InitText.cpp"
  "parser/InitParse.cpp"
  "parser/InitCoe.cpp"
  "parser/InitFormat.cpp"
  "parser/InitConvert.cpp"
  "roles/RoleTable.h"
  "roles/RoleData.cpp"
  "roles/RoleTable.cpp"
  "parser/ConfigParse.h"
  "parser/ConfigInternal.h"
  "parser/ConfigCommon.cpp"
  "parser/ConfigParse.cpp"
  "parser/ConfigDepth.cpp"
  "parser/ConfigNumbers.cpp"
  "parser/ConfigOptions.cpp"
  "parser/ConfigInitPath.cpp"
  "parser/InitLoad.cpp"
  "parser/PortParse.h"
  "parser/PortInternal.h"
  "parser/PortParse.cpp"
  "parser/PortAuto.cpp"
  "parser/PortResolve.cpp"
  "parser/XlsxRead.h"
  "parser/XlsxInternal.h"
  "parser/XlsxSheets.cpp"
  "parser/XlsxRead.cpp"
  "parser/XlsxConfig.cpp"
  "parser/XlsxPorts.cpp"
  "generator/VerilogGen.h"
  "generator/VerilogInternal.h"
  "generator/VerilogGen.cpp"
  "generator/VerilogBehav.cpp"
  "generator/VerilogSram1P.cpp"
  "generator/VerilogSram2P.cpp"
  "generator/VerilogRom.cpp"
  "generator/VerilogCtrl.cpp"
  "generator/TclGen.h"
  "generator/TclInternal.h"
  "generator/TclGen.cpp"
  "generator/TclGuide.cpp"
  "exporter/TemplateWriter.h"
  "exporter/TemplateInternal.h"
  "exporter/TemplateBook.cpp"
  "exporter/TemplateConfig.cpp"
  "exporter/TemplatePorts.cpp"
  "exporter/TemplateExamples.cpp"
  "exporter/TemplateWriter.cpp"
  "api/MemBuilder.h"
  "api/MemBuilder.cpp"
)

add_library(mem_core STATIC ${MEM_CORE_SOURCES})
target_include_directories(mem_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mem_core PUBLIC Qt6::Core toolbox_shared)

if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(mem_core PRIVATE MEM_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(mem_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(mem_core PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(mem_core PRIVATE -include cstdint)
  endif()
endif()

if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(mem_core PRIVATE MEM_HAS_XLSXWRITER)
  target_link_libraries(mem_core PRIVATE xlsxwriter)
endif()
