# 도구 간 공유 코드: 오류 안내 헬퍼, 최근 파일 저장, 파일 변경 감시.
add_library(toolbox_shared STATIC
  "ToolboxMeta.h"
  "WorkspaceState.h"
  "WorkspaceInstances.h"
  "WorkspaceInstances.cpp"
  "WorkspaceInstancesVariant.cpp"
  "WorkspaceGuard.h"
  "ErrorHint.h"
  "DiagKorean.h"
  "DiagKoreanKo.h"
  "DiagFormat.h"
  "RecentFilesStore.h"
  "RecentFilesStore.cpp"
  "FileWatchGuard.h"
  "FileWatchGuard.cpp"
  "FileWatchGuardStable.cpp"
)
target_include_directories(toolbox_shared PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(toolbox_shared PUBLIC Qt6::Core)
