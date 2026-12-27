#include "backend/TopAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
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
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, info.fileName(),
        "폴더를 찾을 수 없습니다(이동/삭제됨).",
        "폴더 경로를 확인하고 다시 선택해 주세요.");
    pushUi();
    return;
  }
  const QString dir =
      info.isDir() ? info.absoluteFilePath() : info.absolutePath();
  loadFolder(dir);
}

void TopAppController::loadFolder(const QString& folderPath) {
  const bool sameFolder = (folderPath_ == folderPath);
  if (!sameFolder && !keepOptsOnNextLoad_) { instOpts_.clear(); }
  keepOptsOnNextLoad_ = false;
  folderPath_ = folderPath;
  hasFolder_ = true;
  reloadNote_.clear();
  recent_.add(folderPath);
  if (autoReload_) { watcher_.watchFile(folderPath); }
  else { watcher_.clear(); }
  applyBuild(top::buildFromFolder(folderPath, topName_, false, instOpts_));
  pruneOptions();
}

void TopAppController::rebuild() {
  if (!hasFolder_) { return; }
  errorDialogOpen_ = false;
  loadFolder(folderPath_);
}

// Top Net Name/Top Type이 둘 다 빈 행만 같은 Signal Name 규칙으로 채운다.
void TopAppController::autoMatch() {
  if (!hasFolder_) { return; }
  errorDialogOpen_ = false;
  applyBuild(top::buildFromFolder(folderPath_, topName_, true, instOpts_));
  pruneOptions();
}
