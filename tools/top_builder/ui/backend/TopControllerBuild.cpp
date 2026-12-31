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
  setNotice(QString(), QString());
  const QFileInfo info(path);
  if (path.isEmpty() || !info.exists()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, info.fileName(),
        "폴더를 찾을 수 없습니다(이동/삭제됨).",
        "폴더 경로를 확인하고 다시 선택해 주세요.");
    statusText_ = "폴더를 찾을 수 없습니다.";
    setNotice("error", "불러오기 실패 — 폴더를 찾을 수 없습니다");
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
    // 폴더를 새로 불러오면 탑 모듈명 기본값은 폴더 이름(식별자로 정리).
    topName_ = top::defaultTopNameFromFolder(folderPath);
    topNameError_ = top::topModuleNameError(topName_);
  }
  folderPath_ = folderPath;
  hasFolder_ = true;
  reloadNote_.clear();
  recent_.add(folderPath);
  applyBuild(top::buildFromFolder(folderPath, topName_, instOpts_,
                                  rowEdits_));
  pruneOptions();
  if (!sameFolder && last_.ok && topNameError_.isEmpty()) {
    statusText_ = QString("불러오기 완료 · 탑 모듈명 '%1'으로 설정되었습니다")
                      .arg(topName_);
    setNotice("ok", statusText_);
    pushUi();
  } else if (!sameFolder && !last_.ok) {
    const QString why = statusText_.isEmpty()
        ? QStringLiteral("오류 안내를 확인하세요.") : statusText_;
    setNotice("error", "불러오기 실패 — " + why);
    pushUi();
  }
}

void TopAppController::rebuild() {
  if (!hasFolder_) { return; }
  errorDialogOpen_ = false;
  loadFolder(folderPath_);
}
