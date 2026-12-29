#include "VpeAppController.h"
#include "VpeFolderController.h"

// 상단 새로고침: 열린 파일/폴더를 다시 읽고 Top 자동 감지도 다시 한다.
void VpeAppController::refresh() {
  if (busy_ || folder_->ui().value("busy").toBool()) { return; }
  const QString folderDir = folder_->ui().value("folder").toString();
  if (screen_ == "folder" && !folderDir.isEmpty()) {
    folder_->openFolder(folderDir);
    return;
  }
  if (!inputPath_.isEmpty()) { startPath(inputPath_); }
}
