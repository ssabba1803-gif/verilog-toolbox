#include "backend/HierAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QUrl>

QString HierAppController::normalizePath(const QString& pathOrUrl) const {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

QString HierAppController::suggestedUrl(const QString& suffix) const {
  QString dir;
  if (hasInput_ && !inputPath_.isEmpty()) {
    const QFileInfo fi(inputPath_);
    dir = fi.isDir() ? fi.absoluteFilePath() : fi.absolutePath();
  }
  if (dir.isEmpty()) {
    dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
  }
  if (dir.isEmpty()) { dir = QDir::homePath(); }
  const QString base =
      (inputLabel_.isEmpty() ? QStringLiteral("hierarchy") : inputLabel_) +
      suffix;
  return QUrl::fromLocalFile(QDir(dir).filePath(base)).toString();
}
