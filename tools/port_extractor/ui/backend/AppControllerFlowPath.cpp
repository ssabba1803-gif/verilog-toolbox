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
    inputPath_.clear();
    resetAutoTop();
    top_.reset();
    errorText_.clear();
    pushUi();
    return;
  }
  const QString suffix = QFileInfo(local).suffix().toLower();
  if (suffix != "v" && suffix != "sv") {
    const QString name = QFileInfo(local).fileName();
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, name,
        "Verilog(.v / .sv) 파일만 열 수 있습니다.",
        "상단 폴더 열기 아이콘으로 RTL 폴더를 선택하세요.");
    statusText_ = "파일을 읽지 못했습니다. 아래 오류 안내를 확인하세요.";
    appendLog(errorText_);
    pushUi();
    return;
  }
  folder_->reset();
  inputPath_ = local;
  resetAutoTop();
  settings_.setLastDir(QFileInfo(local).absolutePath());
  config_ = buildConfig(local);
  resetSteps();
  screen_ = "progress";
  errorText_.clear();
  warningText_.clear();
  warningDetails_.clear();
  excelPath_.clear();
  folderPath_.clear();
  canSave_ = false;
  selectedRows_.clear();
  copyNote_.clear();
  appendLog("분석 시작: " + local);
  startWorker(local, config_);
}

// 시작 화면에 드롭된 경로: 폴더만 연다. 파일 드롭은 상위 폴더를 대신 열지 않고 안내만 남긴다.
void VpeAppController::dropPath(const QString& path) {
  QString local = path;
  if (local.startsWith("file://")) { local = QUrl(local).toLocalFile(); }
  if (QFileInfo(local).isDir()) {
    startPath(local);
    return;
  }
  statusText_ = "폴더만 열 수 있습니다.";
  errorText_ = toolbox::formatError(
      toolbox::ErrorTarget::Settings, QFileInfo(local).fileName(),
      "Port Extractor는 폴더 열기만 지원합니다.",
      "RTL 폴더를 드롭하거나 [폴더 열기]를 눌러 주세요.");
  appendLog(errorText_);
  pushUi();
}
