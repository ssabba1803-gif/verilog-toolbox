set(APB_DEMUX_CORE_SOURCES
  "types/DemuxTypes.h"
  "types/DemuxTypes.cpp"
  "parser/Ident.h"
  "parser/Ident.cpp"
  "parser/Hex16.h"
  "parser/Hex16.cpp"
  "parser/XlsxInternal.h"
  "parser/XlsxRead.h"
  "parser/XlsxRead.cpp"
  "parser/XlsxSheet.cpp"
  "validator/RowChecks.h"
  "validator/RowChecks.cpp"
  "validator/SubTopRules.h"
  "validator/SubTopRules.cpp"
  "validator/SubTopToken.cpp"
  "validator/DuplicateCheck.h"
  "validator/DuplicateCheck.cpp"
  "validator/OverlapCheck.h"
  "validator/OverlapCheck.cpp"
  "validator/RowValidator.h"
  "validator/RowValidator.cpp"
  "generator/DefineGen.h"
  "generator/DefineGen.cpp"
  "generator/ModuleGen.h"
  "generator/ModuleGen.cpp"
  "generator/TopGen.h"
  "generator/TopGen.cpp"
  "generator/DemuxGenerator.h"
  "generator/DemuxGenerator.cpp"
  "exporter/TemplateWriter.h"
  "exporter/TemplateWriter.cpp"
  "exporter/OutputWriter.h"
  "exporter/OutputWriter.cpp"
  "exporter/OutputStage.cpp"
  "exporter/OutputStage.h"
  "sim/TbInternal.h"
  "sim/TbGen.h"
  "sim/TbGen.cpp"
  "sim/TbDecls.cpp"
  "sim/TbTasks.cpp"
  "sim/TbInit.cpp"
  "sim/TbTopGen.h"
  "sim/TbTopInternal.h"
  "sim/TbTopGen.cpp"
  "sim/TbTopDecls.cpp"
  "sim/TbTopTasks.cpp"
  "sim/TbTopInit.cpp"
  "sim/StaticCheck.h"
  "sim/StaticCheck.cpp"
  "sim/TopCheck.h"
  "sim/TopCheck.cpp"
  "sim/TopVerify.h"
  "sim/TopVerify.cpp"
  "sim/VerifyRunner.h"
  "sim/VerifyRunner.cpp"
  "sim/VerifyCases.cpp"
  "sim/VerifyCases.h"
  "diagram/DemuxDiagram.h"
  "diagram/DiagramInternal.h"
  "diagram/DiagramUtil.cpp"
  "diagram/DemuxDiagramModel.cpp"
  "diagram/ModuleDiagramSvg.cpp"
  "diagram/ModuleSlaveSvg.cpp"
  "diagram/OverviewDiagramSvg.cpp"
  "api/DemuxBuilder.h"
  "api/DemuxBuilder.cpp"
)

add_library(apb_demux_core STATIC ${APB_DEMUX_CORE_SOURCES})
target_include_directories(apb_demux_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(apb_demux_core PUBLIC Qt6::Core toolbox_shared)

if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(apb_demux_core PRIVATE ADG_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(apb_demux_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(apb_demux_core PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(apb_demux_core PRIVATE -include cstdint)
  endif()
endif()

if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(apb_demux_core PRIVATE ADG_HAS_XLSXWRITER)
  target_link_libraries(apb_demux_core PRIVATE xlsxwriter)
endif()
