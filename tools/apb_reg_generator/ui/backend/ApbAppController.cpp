#include "backend/ApbAppController.h"
#include <QClipboard>
#include <QGuiApplication>
#include <QStringList>
#include <QUrl>
#include "validator/IdentifierRules.h"

ApbAppController::ApbAppController(QObject* parent) : QObject(parent) {
  preview_ = new PreviewTableModel(this);
  errors_ = new ErrorListModel(this);
  moduleError_ = apb::moduleNameError(moduleName_);
  statusText_ = QStringLiteral(
      "템플릿을 내려받아 Bit/Signal을 채운 뒤 엑셀 파일을 여세요.");
  connect(&watcher_, &toolbox::FileWatchGuard::fileStable,
          this, &ApbAppController::onWatchedFileStable);
  pushUi();
}

QObject* ApbAppController::previewModel() const { return preview_; }

QObject* ApbAppController::errorModel() const { return errors_; }

QString ApbAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void ApbAppController::refreshPreview() {
  preview_->setRows(doc_.rows);
}

void ApbAppController::closeErrors() {
  errorDialogOpen_ = false;
  pushUi();
}

void ApbAppController::copyErrors() {
  QStringList lines;
  for (const apb::ValidationError& err : lastResult_.errors) {
    lines << err.toText();
  }
  QGuiApplication::clipboard()->setText(lines.join("\n"));
  statusText_ = QString("오류 목록 %1건을 클립보드에 복사했습니다.")
                    .arg(lastResult_.errorCount());
  pushUi();
}

void ApbAppController::pushUi() {
  QVariantMap map;
  map.insert("hasFile", doc_.loaded);
  map.insert("fileName", fileName_);
  map.insert("excelPath", excelPath_);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("moduleName", moduleName_);
  map.insert("moduleError", moduleError_);
  map.insert("moduleValid", moduleError_.isEmpty());
  map.insert("validationOk", validationOk_);
  map.insert("errorCount", lastResult_.errorCount());
  map.insert("errorDialogOpen", errorDialogOpen_);
  map.insert("codeReady", codeReady_);
  map.insert("codeText", codeText_);
  map.insert("previewCount", preview_->count());
  map.insert("simEnabled", simEnabled_);
  map.insert("simDialogOpen", simDialogOpen_);
  map.insert("simPass", simPass_);
  map.insert("simMissing", simMissing_);
  map.insert("simRunning", simRunning_);
  map.insert("simTitle", simTitle_);
  map.insert("simLog", simLog_);
  map.insert("suggestedHeaderUrl", suggestedBaseUrl(".h"));
  map.insert("suggestedSpecUrl", suggestedBaseUrl(".html"));
  map.insert("recentFiles", recent_.entries());
  map.insert("autoReload", autoReload_);
  map.insert("reloadNote", reloadNote_);
  ui_ = map;
  emit uiChanged();
}

ApbAppController::~ApbAppController() {
  if (simCancel_) { simCancel_->store(true); }
  // 워커가 끝날 때까지 기다린다(취소 플래그를 주기적으로 확인함).
  simPool_.waitForDone(-1);
}
