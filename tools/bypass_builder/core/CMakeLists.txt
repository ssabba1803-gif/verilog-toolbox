set(BYPASS_CORE_SOURCES
  "types/BypassTypes.h"
  "types/BypassError.cpp"
  "parser/TextRules.h"
  "parser/TextRules.cpp"
  "parser/WidthEval.h"
  "parser/WidthEvalInternal.h"
  "parser/WidthEval.cpp"
  "parser/WidthEvalParse.cpp"
  "parser/WidthEvalPrimary.cpp"
  "parser/ConstantRules.h"
  "parser/ConstantInternal.h"
  "parser/ConstantParts.cpp"
  "parser/ConstantVerilog.cpp"
  "parser/ConstantRules.cpp"
  "parser/PortSyntax.h"
  "parser/PortSyntax.cpp"
  "parser/WidthQuery.h"
  "parser/WidthQuery.cpp"
  "parser/XlsxCells.h"
  "parser/XlsxCells.cpp"
  "parser/XlsxInternal.h"
  "parser/XlsxInside.h"
  "parser/XlsxInside.cpp"
  "parser/XlsxRowParts.cpp"
  "parser/XlsxRowRead.cpp"
  "parser/XlsxFinalize.cpp"
  "parser/XlsxReader.h"
  "parser/XlsxReader.cpp"
  "parser/VerilogHeader.h"
  "parser/VerilogMask.cpp"
  "parser/VerilogHeader.cpp"
  "parser/VerilogHeaderLegacy.cpp"
  "parser/VerilogReader.h"
  "parser/VerilogReaderInternal.h"
  "parser/VerilogReaderParts.cpp"
  "parser/VerilogHeaderLoad.cpp"
  "parser/VerilogReader.cpp"
  "validator/RuleResolver.h"
  "validator/RuleResolverInternal.h"
  "validator/RuleDirect.cpp"
  "validator/RuleConstant.cpp"
  "validator/RuleResolver.cpp"
  "generator/VerilogGenerator.h"
  "generator/VerilogGenerator.cpp"
  "exporter/TemplateInternal.h"
  "exporter/TemplateBook.cpp"
  "exporter/TemplateWriter.h"
  "exporter/TemplateWriter.cpp"
  "api/BypassBuilder.h"
  "api/BypassBuilder.cpp"
)

add_library(bypass_core STATIC ${BYPASS_CORE_SOURCES})
target_include_directories(bypass_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(bypass_core PUBLIC Qt6::Core toolbox_shared vpe_core)

if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(bypass_core PRIVATE BP_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(bypass_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(bypass_core PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(bypass_core PRIVATE -include cstdint)
  endif()
endif()

if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(bypass_core PRIVATE BP_HAS_XLSXWRITER)
  target_link_libraries(bypass_core PRIVATE xlsxwriter)
endif()
