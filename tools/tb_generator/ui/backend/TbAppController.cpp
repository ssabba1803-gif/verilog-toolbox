#include "backend/TbAppController.h"
#include <QUrl>

TbAppController::TbAppController(QObject* parent) : QObject(parent) {
  statusText_ = QStringLiteral(
      "① .v 또는 .xlsx 파일을 여세요. 포트를 읽어 테스트벤치 틀을 만듭니다.");
  connect(&watcher_, &toolbox::FileWatchGuard::fileStable,
          this, &TbAppController::onWatchedFileStable);
  pushUi();
}

QString TbAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl.trimmed();
}

void TbAppController::notifyToast(const QString& text, bool ok) {
  toastText_ = text;
  toastOk_ = ok;
  ++toastSerial_;
  pushUi();
}

void TbAppController::pushUi() {
  QVariantMap map;
  map.insert("hasFile", hasFile_);
  map.insert("fileName", fileName_);
  map.insert("inputPath", inputPath_);
  map.insert("moduleName", design_.moduleName);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("codeText", code_);
  map.insert("codeReady", codeReady_);
  map.insert("clockName", clockName_);
  map.insert("resetName", resetName_);
  map.insert("resetActiveLow", resetActiveLow_);
  map.insert("autoReload", autoReload_);
  map.insert("reloadNote", reloadNote_);
  map.insert("fromExcel", fromExcel_);
  map.insert("toastText", toastText_);
  map.insert("toastSerial", toastSerial_);
  map.insert("toastOk", toastOk_);
  map.insert("savedPath", savedPath_);
  map.insert("recentFiles", recent_.entries());
  map.insert("suggestedUrl", suggestedUrl_);
  map.insert("moduleNameDisplay", design_.moduleName);
  ui_ = map;
  emit uiChanged();
}
