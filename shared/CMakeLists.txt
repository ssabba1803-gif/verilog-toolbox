# 도구 간 공유 코드: 오류 안내 헬퍼, 최근 파일 저장, 파일 변경 감시.
add_library(toolbox_shared STATIC
  "ToolboxMeta.h"
  "ErrorHint.h"
  "DiagKorean.h"
  "DiagKoreanKo.h"
  "DiagFormat.h"
  "RecentFilesStore.h"
  "RecentFilesStore.cpp"
  "TempCleanup.h"
  "TempCleanup.cpp"
  "TempCleanupMatch.h"
  "TempCleanupMatch.cpp"
  "FileWatchGuard.h"
  "FileWatchGuard.cpp"
  "FileWatchGuardStable.cpp"
  "ReservedKeywords.h"
  "SimTools.h"
  "SimTools.cpp"
  "VerilogLiteral.h"
  "VerilogLiteral.cpp"
  "XlsxCellValue.h"
  "XlsxCellLimit.h"
  "XlsxCellLimit.cpp"
)
target_include_directories(toolbox_shared PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(toolbox_shared PUBLIC Qt6::Core)
if(TOOLBOX_HAS_OPENXLSX)
  target_compile_definitions(toolbox_shared PRIVATE TOOLBOX_SHARED_HAS_OPENXLSX)
  target_sources(toolbox_shared PRIVATE "XlsxCellValue.cpp")
  if(TARGET OpenXLSX::OpenXLSX)
    target_link_libraries(toolbox_shared PRIVATE OpenXLSX::OpenXLSX)
  else()
    target_link_libraries(toolbox_shared PRIVATE OpenXLSX)
  endif()
else()
  target_sources(toolbox_shared PRIVATE "XlsxCellValueStub.cpp")
endif()
