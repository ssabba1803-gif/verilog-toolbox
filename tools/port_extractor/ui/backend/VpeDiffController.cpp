#include "backend/VpeDiffController.h"
#include <QFileInfo>
#include <QUrl>
#include "backend/PortDiffWorker.h"

VpeDiffController::VpeDiffController(QObject* parent) : QObject(parent) {
  pushUi();
}

VpeDiffController::~VpeDiffController() {
  if (worker_ != nullptr) { worker_->wait(); }
}

QString VpeDiffController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void VpeDiffController::openDiff() {
  open_ = true;
  errorText_.clear();
  pushUi();
}

void VpeDiffController::closeDiff() {
  if (busy_) { return; }
  open_ = false;
  pushUi();
}

void VpeDiffController::setDiffOldFile(const QString& pathOrUrl) {
  oldPath_ = normalizePath(pathOrUrl);
  oldLabel_ = QFileInfo(oldPath_).fileName();
  errorText_.clear();
  summaryText_.clear();
  done_ = false;
  rows_.clear();
  pushUi();
}

void VpeDiffController::setDiffNewFile(const QString& pathOrUrl) {
  newPath_ = normalizePath(pathOrUrl);
  newLabel_ = QFileInfo(newPath_).fileName();
  errorText_.clear();
  summaryText_.clear();
  done_ = false;
  rows_.clear();
  pushUi();
}

void VpeDiffController::pushUi() {
  QVariantMap map;
  map.insert("diffOpen", open_);
  map.insert("diffBusy", busy_);
  map.insert("diffDone", done_);
  map.insert("diffOldLabel", oldLabel_);
  map.insert("diffNewLabel", newLabel_);
  map.insert("diffError", errorText_);
  map.insert("diffSummary", summaryText_);
  map.insert("diffCopyNote", copyNote_);
  map.insert("diffRows", rows_);
  ui_ = map;
  emit uiChanged();
}
