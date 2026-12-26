# 도구 간 공유 헤더 전용 INTERFACE 라이브러리 (코드 없음).
add_library(toolbox_shared INTERFACE)
target_include_directories(toolbox_shared INTERFACE
  "${CMAKE_CURRENT_SOURCE_DIR}")
target_sources(toolbox_shared INTERFACE "ToolboxMeta.h"
               "WorkspaceState.h" "WorkspaceGuard.h")
