#include "VpeAppController.h"
#include <QFileInfo>
#include <QUrl>
#include "ErrorHint.h"
#include "VpeFolderController.h"

void VpeAppController::startPath(const QString& path) {
  if (busy_) { return; }
  if (folder_->ui().value("busy").toBool()) { return; }
  QString local = path;
  if (local.startsWith("file://")) { local = QUrl(local).toLocalFile(); }
  if (!QFileInfo::exists(local)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(local).fileName(),
        "파일을 찾을 수 없습니다(이동/삭제됨).",
        "파일 경로를 확인하고 다시 선택해 주세요.");
    appendLog(errorText_);
    pushUi();
    return;
  }
  if (QFileInfo(local).isDir()) {
    folder_->openFolder(local);
    screen_ = "folder";
    pushUi();
    return;
  }
  folder_->reset();
  inputPath_ = local;
  reloadNote_.clear();
  if (autoReload_) { watcher_.watchFile(local); }
  else { watcher_.clear(); }
  settings_.setLastDir(QFileInfo(local).absolutePath());
  config_ = buildConfig(local);
  resetSteps();
  screen_ = "progress";
  errorText_.clear();
  warningText_.clear();
  excelPath_.clear();
  folderPath_.clear();
  canSave_ = false;
  selectedRows_.clear();
  copyNote_.clear();
  appendLog("분석 시작: " + local);
  startWorker(local, config_);
}
