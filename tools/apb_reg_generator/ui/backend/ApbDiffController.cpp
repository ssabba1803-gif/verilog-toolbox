#include "backend/ApbDiffController.h"
#include <QFileInfo>
#include <QUrl>
#include "backend/ApbAppController.h"

ApbDiffController::ApbDiffController(ApbAppController* apb, QObject* parent)
    : QObject(parent), apb_(apb) {
  statusText_ = "예전 맵과 새 맵을 고른 뒤 [비교]를 누르세요.";
  pushUi();
}

QString ApbDiffController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void ApbDiffController::pushUi() {
  QVariantMap map;
  map.insert("diffOpen", open_);
  map.insert("oldPath", oldPath_);
  map.insert("newPath", newPath_);
  map.insert("oldName", oldPath_.isEmpty() ? QString()
              : QFileInfo(oldPath_).fileName());
  map.insert("newName", newPath_.isEmpty() ? QString()
              : QFileInfo(newPath_).fileName());
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("hasResult", hasResult_);
  map.insert("entries", entries_);
  map.insert("entryCount", static_cast<int>(entries_.size()));
  map.insert("summaryText", summaryText_);
  map.insert("headerImpact", headerImpact_);
  map.insert("headerLines", headerLines_);
  ui_ = map;
  emit uiChanged();
}

void ApbDiffController::openDiff() {
  open_ = true;
  oldPath_.clear();
  newPath_.clear();
  hasResult_ = false;
  errorText_.clear();
  entries_.clear();
  headerLines_.clear();
  headerImpact_ = false;
  if (apb_ != nullptr) {
    newPath_ = apb_->ui().value("excelPath").toString();
  }
  statusText_ = "예전 맵과 새 맵을 고른 뒤 [비교]를 누르세요.";
  pushUi();
}

void ApbDiffController::closeDiff() {
  open_ = false;
  pushUi();
}

void ApbDiffController::setOldFile(const QString& pathOrUrl) {
  oldPath_ = normalizePath(pathOrUrl);
  hasResult_ = false;
  errorText_.clear();
  statusText_ = "예전 맵을 선택했습니다. [비교]를 누르세요.";
  pushUi();
}

void ApbDiffController::setNewFile(const QString& pathOrUrl) {
  newPath_ = normalizePath(pathOrUrl);
  hasResult_ = false;
  errorText_.clear();
  statusText_ = "새 맵을 선택했습니다. [비교]를 누르세요.";
  pushUi();
}
