set(TOP_CORE_SOURCES
  "types/TopError.h"
  "types/TopError.cpp"
  "types/TopModel.h"
  "types/NetInfo.h"
  "types/BuildResult.h"
  "parser/VerilogKeywords.h"
  "parser/VerilogKeywords.cpp"
  "parser/TokenRules.h"
  "parser/TokenRules.cpp"
  "parser/BitDepthExpr.h"
  "parser/BitDepthInternal.h"
  "parser/BitDepthParser.h"
  "parser/BitDepthToken.cpp"
  "parser/BitDepthArith.cpp"
  "parser/BitDepthParse.cpp"
  "parser/BitDepthPrimary.cpp"
  "parser/FileNameRule.h"
  "parser/FileNameRule.cpp"
  "parser/TopNameRule.h"
  "parser/TopNameRule.cpp"
  "parser/FolderScan.h"
  "parser/FolderScan.cpp"
  "parser/SheetPick.h"
  "parser/SheetPick.cpp"
  "parser/XlsxCell.h"
  "parser/XlsxCell.cpp"
  "parser/RowInternal.h"
  "parser/RowFields.cpp"
  "parser/RowNet.cpp"
  "parser/RowValidator.h"
  "parser/RowValidator.cpp"
  "parser/WorkbookInternal.h"
  "parser/WorkbookOpen.cpp"
  "parser/WorkbookReader.h"
  "parser/WorkbookReader.cpp"
  "validator/NetInternal.h"
  "validator/NetInternal.cpp"
  "validator/NetCollect.cpp"
  "validator/NetChecks.cpp"
  "validator/NetTypeCheck.cpp"
  "validator/NetWireCheck.cpp"
  "validator/NetValidator.h"
  "validator/NetValidator.cpp"
  "validator/ModuleSignalChecks.h"
  "validator/ModuleSignalInternal.h"
  "validator/ModuleSignalChecks.cpp"
  "validator/SameModuleCheck.cpp"
  "generator/GenFormat.h"
  "generator/GenFormat.cpp"
  "generator/GenHeader.cpp"
  "generator/GenInstances.cpp"
  "generator/TopGenerator.h"
  "generator/TopGenerate.cpp"
  "io/XlsxPathInternal.h"
  "io/XlsxPathWin.cpp"
  "io/XlsxPath.h"
  "io/XlsxPath.cpp"
  "io/SafeSaveInternal.h"
  "io/SafeSaveReplace.cpp"
  "io/SafeSave.h"
  "io/SafeSave.cpp"
  "builder/TopBuilder.h"
  "builder/TopBuilder.cpp"
)

add_library(top_core STATIC ${TOP_CORE_SOURCES})
target_include_directories(top_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(top_core PUBLIC Qt6::Core)

# --- 공통 의존성 연결 (루트 CMakeLists가 third_party/를 한 번만 로드) ---
if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(top_core PRIVATE TOP_HAS_OPENXLSX)
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(top_core PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(top_core PRIVATE OpenXLSX)
  endif()
  if(TOOLBOX_NEEDS_CSTDINT_FIX)
    target_compile_options(top_core PRIVATE -include cstdint)
  endif()
endif()
