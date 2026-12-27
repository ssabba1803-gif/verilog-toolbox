#include "backend/BypassAppController.h"
#include <QDir>
#include <QStandardPaths>
#include <QUrl>

BypassAppController::BypassAppController(QObject* parent) : QObject(parent) {
  statusText_ = QStringLiteral(
      "① Excel(.xlsx) 파일을 여세요. Port Extractor 5열 Excel 그대로, 또는 "
      "output 행의 Bypass 칸을 채운 6열 Excel이면 대체 모듈을 만듭니다.");
  connect(&watcher_, &toolbox::FileWatchGuard::fileStable,
          this, &BypassAppController::onWatchedFileStable);
  pushUi();
}

QString BypassAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

void BypassAppController::applyResult(const bypass::BypassResult& res) {
  last_ = res;
  codeReady_ = res.ok;
  errorText_ = res.ok ? QString() : res.errorText();
  const QFileInfo info(inputPath_);
  if (res.outputName.isEmpty()) {
    suggestedUrl_.clear();
    return;
  }
  suggestedUrl_ = QUrl::fromLocalFile(
      info.absolutePath() + "/" + res.outputName + ".v").toString();
}

QString BypassAppController::templateSuggestedUrl() const {
  QString dir;
  QString base = QStringLiteral("bypass_template.xlsx");
  if (hasFile_ && !inputPath_.isEmpty() &&
      !last_.design.moduleName.isEmpty()) {
    dir = QFileInfo(inputPath_).absolutePath();
    base = last_.design.moduleName + "_bypass_template.xlsx";
  } else {
    dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (dir.isEmpty()) { dir = QDir::homePath(); }
  }
  return QUrl::fromLocalFile(QDir(dir).filePath(base)).toString();
}
