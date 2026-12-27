#include "backend/HierAppController.h"
#include <QDir>
#include <QFileInfo>
#include "ErrorHint.h"

void HierAppController::openFolder(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  cfg_ = hv::ScanConfig{};
  applyOptionsToConfig(excludeText_, definesText_);
  cfg_.inputs = {path.toStdString()};
  inputPath_ = path;
  inputLabel_ = QDir(path).dirName();
  hasInput_ = true;
  hasSyntax_ = false;
  recent_.add(path);
  extract();
}

void HierAppController::openFilelist(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  cfg_ = hv::ScanConfig{};
  applyOptionsToConfig(excludeText_, definesText_);
  cfg_.inputs = {path.toStdString()};
  inputPath_ = path;
  inputLabel_ = QFileInfo(path).completeBaseName();
  hasInput_ = true;
  hasSyntax_ = false;
  recent_.add(path);
  extract();
}

void HierAppController::openFiles(const QStringList& paths) {
  if (paths.isEmpty()) { return; }
  cfg_ = hv::ScanConfig{};
  applyOptionsToConfig(excludeText_, definesText_);
  for (const QString& p : paths) {
    cfg_.inputs.push_back(normalizePath(p).toStdString());
  }
  inputPath_ = normalizePath(paths.first());
  inputLabel_ = QStringLiteral("files_%1").arg(static_cast<int>(paths.size()));
  hasInput_ = true;
  hasSyntax_ = false;
  extract();
}

void HierAppController::openRecent(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (!QFileInfo::exists(path)) {
    recent_.pruneMissing();
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings, path,
        QStringLiteral("최근에 연 경로가 없습니다(이동/삭제됨)."),
        QStringLiteral("폴더나 .f 파일을 다시 여세요."));
    pushUi();
    return;
  }
  if (QFileInfo(path).isFile() && path.endsWith(".f", Qt::CaseInsensitive)) {
    openFilelist(path);
    return;
  }
  openFolder(path);
}
