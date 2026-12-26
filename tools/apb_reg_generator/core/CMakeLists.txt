set(APB_CORE_SOURCES
  "types/AddressConstants.h"
  "types/FieldDef.h"
  "types/AddressRow.h"
  "types/SignalConn.h"
  "types/ValidationError.h"
  "types/ValidationError.cpp"
  "types/RtlDesign.h"
  "types/MapDocument.h"
  "types/MapDocument.cpp"
  "types/ValidationResult.h"
  "parser/RangeUtil.h"
  "parser/RangeUtil.cpp"
  "parser/ReadablePath.h"
  "parser/ReadablePathInternal.h"
  "parser/ReadablePath.cpp"
  "parser/ReadablePathOs.cpp"
  "parser/RangeParse.cpp"
  "parser/BitSignalParser.h"
  "parser/BitSignalParser.cpp"
  "parser/ConnectionParser.h"
  "parser/ConnectionParser.cpp"
  "parser/XlsxCellText.h"
  "parser/XlsxCellText.cpp"
  "parser/AddressSheetReader.h"
  "parser/AddressSheetReader.cpp"
  "parser/ConnectionSheetReader.h"
  "parser/ConnectionSheetReader.cpp"
  "parser/AddressMapReader.h"
  "parser/AddressMapReader.cpp"
  "validator/IdentifierRules.h"
  "validator/IdentifierRules.cpp"
  "validator/VerilogKeywords.cpp"
  "validator/MapValidator.h"
  "validator/MapValidator.cpp"
  "validator/MapRowValidator.cpp"
  "validator/MapFieldValidator.cpp"
  "validator/CompletenessValidator.h"
  "validator/CompletenessValidator.cpp"
  "validator/SignalMerger.h"
  "validator/SignalMerger.cpp"
  "validator/SignalReadOnlyCheck.cpp"
  "validator/ConnectionValidator.h"
  "validator/ConnectionValidator.cpp"
  "validator/ConnectionRowCheck.cpp"
  "validator/ConnectionInputCheck.cpp"
  "validator/ConnectionCoverageCheck.cpp"
  "validator/ConnectionRegNameCheck.cpp"
  "validator/RtlDesignBuilder.h"
  "validator/RtlDesignBuilder.cpp"
  "validator/ValidationRunner.h"
  "validator/ValidationRunner.cpp"
  "generator/SafeFileReplace.h"
  "generator/SafeFileReplace.cpp"
  "generator/TemplateFormats.h"
  "generator/TemplateFormats.cpp"
  "generator/TemplateAddressSheet.cpp"
  "generator/TemplateConnectionSheet.cpp"
  "generator/TemplateWriter.h"
  "generator/TemplateWriter.cpp"
  "generator/VerilogInternal.h"
  "generator/VerilogParts.h"
  "generator/VerilogPorts.cpp"
  "generator/VerilogWrite.cpp"
  "generator/VerilogRead.cpp"
  "generator/VerilogRegWires.cpp"
  "generator/VerilogOutputs.cpp"
  "generator/VerilogGenerator.h"
  "generator/VerilogGenerator.cpp"
  "generator/CHeaderInternal.h"
  "generator/CHeaderGenerator.h"
  "generator/CHeaderGenerator.cpp"
  "generator/CHeaderFormat.cpp"
  "generator/CHeaderSafe.cpp"
  "generator/CHeaderSignals.cpp"
  "generator/SpecDocInternal.h"
  "generator/SpecDocGenerator.h"
  "generator/SpecDocRows.cpp"
  "generator/SpecDocText.cpp"
  "generator/SpecDocHtml.cpp"
  "generator/SpecDocMarkdown.cpp"
  "sim/SimTbInternal.h"
  "sim/SimTbGenerator.h"
  "sim/SimTbGenerator.cpp"
  "sim/SimTbDecls.cpp"
  "sim/SimTbTasks.cpp"
  "sim/SimRunInternal.h"
  "sim/SimProc.cpp"
  "sim/SimTbSteps.cpp"
  "sim/SimTbStepsUtil.cpp"
  "sim/SimModel.cpp"
  "sim/SimRunner.h"
  "sim/SimTools.cpp"
  "sim/SimRun.cpp"
)

add_library(apb_core STATIC ${APB_CORE_SOURCES})
target_include_directories(apb_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(apb_core PUBLIC Qt6::Core)

# --- 공통 의존성 연결 (루트 CMakeLists가 third_party/를 한 번만 로드) ---
if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(apb_core PRIVATE APB_HAS_XLSXWRITER)
  target_link_libraries(apb_core PRIVATE xlsxwriter)
endif()

if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(apb_core PRIVATE APB_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(apb_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(apb_core PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(apb_core PRIVATE -include cstdint)
  endif()
endif()
