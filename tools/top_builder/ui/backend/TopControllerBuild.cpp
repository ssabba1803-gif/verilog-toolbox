#include "backend/TopAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "backend/TopPipeline.h"
#include "builder/TopBuilder.h"
#include "parser/TopNameRule.h"

bool TopAppController::canRegenerate() const {
  return topNameError_.isEmpty() && hasFolder_ && last_.errors.isEmpty() &&
      !last_.modules.isEmpty();
}

void TopAppController::openFolder(const QString& pathOrUrl) {
  if (pipeline_ && pipeline_->active()) { pipeline_->stop(); }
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
  if (!sameFolder) {
    instOpts_.clear();
    rowEdits_.clear();
    checkFilter_ = "all";
  }
  folderPath_ = folderPath;
  hasFolder_ = true;
  reloadNote_.clear();
  recent_.add(folderPath);
  if (autoReload_) { watcher_.watchFile(folderPath); }
  else { watcher_.clear(); }
  applyBuild(top::buildFromFolder(folderPath, topName_, instOpts_,
                                  rowEdits_));
  pruneOptions();
}

void TopAppController::rebuild() {
  if (!hasFolder_) { return; }
  errorDialogOpen_ = false;
  loadFolder(folderPath_);
}
