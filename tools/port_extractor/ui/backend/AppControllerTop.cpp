#include "VpeAppController.h"
#include <QFileInfo>
#include <QUrl>
#include "ErrorHint.h"
#include "VpeFolderController.h"

namespace {
QString topLocalPath(const QString& path) {
  if (path.startsWith("file://")) { return QUrl(path).toLocalFile(); }
  return path;
}
}  // namespace

void VpeAppController::chooseTopFile(const QString& path) {
  if (busy_) { return; }
  if (folder_->ui().value("busy").toBool()) { return; }
  const QString local = topLocalPath(path);
  const QFileInfo fi(local);
  if (!fi.exists()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, fi.fileName(),
        "Top 파일을 찾을 수 없습니다(이동/삭제됨).",
        "Top 파일 경로를 확인하고 다시 선택해 주세요.");
    appendLog(errorText_);
    pushUi();
    return;
  }
  const QString suffix = fi.suffix().toLower();
  if (suffix != "v" && suffix != "sv") {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, fi.fileName(),
        "Top 파일은 Verilog(.v / .sv)만 넣을 수 있습니다.",
        "[Top 파일 선택]에서 .v 또는 .sv 파일을 고르세요.");
    appendLog(errorText_);
    pushUi();
    return;
  }
  top_.path = local;
  top_.choice.clear();
  top_.status.clear();
  top_.warn = false;
  errorText_.clear();
  appendLog("Top 파일 선택: " + local);
  if (inputPath_.isEmpty()) { pushUi(); return; }
  recompute();
}

void VpeAppController::clearTopFile() {
  if (busy_) { return; }
  top_.reset();
  errorText_.clear();
  appendLog("Top 파일 해제");
  if (inputPath_.isEmpty()) { pushUi(); return; }
  recompute();
}
