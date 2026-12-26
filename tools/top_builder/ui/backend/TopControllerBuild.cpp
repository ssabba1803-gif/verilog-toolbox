#include "backend/TopAppController.h"
#include <QFileInfo>
#include "builder/TopBuilder.h"
#include "parser/TopNameRule.h"

bool TopAppController::canRegenerate() const {
  return topNameError_.isEmpty() && hasFolder_ && last_.errors.isEmpty() &&
      !last_.modules.isEmpty();
}

void TopAppController::openFolder(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  errorText_.clear();
  errorDialogOpen_ = false;
  const QFileInfo info(path);
  if (path.isEmpty() || !info.exists()) {
    errorText_ = "폴더를 찾을 수 없습니다: " + path;
    pushUi();
    return;
  }
  const QString dir =
      info.isDir() ? info.absoluteFilePath() : info.absolutePath();
  loadFolder(dir);
}

void TopAppController::loadFolder(const QString& folderPath) {
  folderPath_ = folderPath;
  hasFolder_ = true;
  applyBuild(top::buildFromFolder(folderPath, topName_));
}

void TopAppController::rebuild() {
  if (!hasFolder_) { return; }
  errorDialogOpen_ = false;
  loadFolder(folderPath_);
}
