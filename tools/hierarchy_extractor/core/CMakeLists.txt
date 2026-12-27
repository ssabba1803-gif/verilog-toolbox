set(HIER_CORE_SOURCES
  "types/ScanConfig.h"
  "types/HierarchyTypes.h"
  "types/ConnectTypes.h"
  "types/ReportTypes.h"
  "types/ResultTypes.h"
  "scan/PathUtil.h"
  "scan/PathUtil.cpp"
  "scan/PathConvert.cpp"
  "scan/PathUtilTime.cpp"
  "scan/Glob.h"
  "scan/Glob.cpp"
  "scan/FilelistParser.h"
  "scan/FilelistLines.h"
  "scan/FilelistParserInternal.h"
  "scan/FilelistParser.cpp"
  "scan/FilelistParserUtil.cpp"
  "scan/FilelistLines.cpp"
  "scan/FolderScanner.h"
  "scan/FolderScannerInternal.h"
  "scan/FolderScanner.cpp"
  "scan/FolderScannerClassify.cpp"
  "scan/FolderScannerFilelist.cpp"
  "scan/FolderScannerWalk.cpp"
  "scan/IncludeGraph.h"
  "scan/IncludeGraph.cpp"
  "scan/IncludeGraphUsed.cpp"
  "scan/FilelistWriter.h"
  "scan/FilelistWriter.cpp"
  "frontend/SlangRun.h"
  "frontend/SlangRunOnce.h"
  "frontend/SlangRun.cpp"
  "frontend/SlangRunOnce.cpp"
  "frontend/SlangPath.h"
  "frontend/SlangStage.cpp"
  "frontend/SlangStageInternal.h"
  "frontend/SlangStageCopy.h"
  "frontend/SlangStageCopy.cpp"
  "frontend/SlangStageWin.cpp"
  "frontend/SlangRelFile.cpp"
  "frontend/DiagConvert.h"
  "frontend/DiagConvert.cpp"
  "frontend/AstTraverse.h"
  "frontend/AstTraverse.cpp"
  "frontend/AstTraverseNode.cpp"
  "frontend/ModuleDefs.h"
  "frontend/ModuleDefs.cpp"
  "frontend/ConnectRefs.h"
  "frontend/ConnectRefs.cpp"
  "frontend/ConnectSelect.h"
  "frontend/ConnectSelect.cpp"
  "frontend/ConnectCollect.h"
  "frontend/ConnectCollect.cpp"
  "frontend/ConnectCollector.h"
  "frontend/ConnectPorts.cpp"
  "frontend/ConnectSignals.cpp"
  "frontend/ConnectInternal.h"
  "frontend/ConnectNames.h"
  "frontend/ConnectNames.cpp"
  "frontend/ConnectFinalize.cpp"
  "frontend/ConnectFilter.h"
  "frontend/ConnectFilter.cpp"
  "report/DepthFilter.h"
  "report/DepthFilter.cpp"
  "report/ReportBook.h"
  "report/ReportBook.cpp"
  "report/ReportBookSheets.cpp"
  "report/ReportBookSummary.cpp"
  "report/ReportBookDepth.cpp"
  "report/TreeText.h"
  "report/TreeText.cpp"
  "report/SyntaxReport.h"
  "report/SyntaxReport.cpp"
  "exporter/HierXlsxWriter.h"
  "exporter/HierXlsxWriter.cpp"
  "exporter/HierXlsxSheet.cpp"
  "api/HierarchyExtractor.h"
  "api/HierarchyExtractorInternal.h"
  "api/HierarchyExtractor.cpp"
  "api/HierarchyExtractorFiles.cpp"
  "api/HierarchyExtractorEntries.cpp"
  "api/HierarchyExtractorEntryList.cpp"
  "api/FolderSyntaxCheck.h"
  "api/FolderSyntaxCheck.cpp"
)

add_library(hier_core STATIC ${HIER_CORE_SOURCES})
target_include_directories(hier_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(hier_core PUBLIC Qt6::Core toolbox_shared)

if(TOOLBOX_HAS_SLANG)
  target_compile_definitions(hier_core PUBLIC HIER_HAS_SLANG)
  if(TARGET slang::slang)
    target_link_libraries(hier_core PUBLIC slang::slang)
  else()
    target_link_libraries(hier_core PUBLIC slang)
  endif()
endif()

if(TOOLBOX_HAS_XLSXWRITER)
  target_compile_definitions(hier_core PRIVATE HIER_HAS_XLSXWRITER)
  target_link_libraries(hier_core PRIVATE xlsxwriter)
endif()
