#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include "ErrorHint.h"

QString TopAppController::suggestedSaveUrl() const {
  if (folderPath_.isEmpty()) { return QString(); }
  const QString name = topName_.isEmpty() ? QString("top.v")
                                          : topName_ + ".v";
  return QUrl::fromLocalFile(QDir(folderPath_).filePath(name)).toString();
}

QString TopAppController::suggestedExportUrl(const QString& suffix) const {
  if (folderPath_.isEmpty()) { return QString(); }
  const QString base = topName_.isEmpty() ? QString("top") : topName_;
  return QUrl::fromLocalFile(
      QDir(folderPath_).filePath(base + suffix)).toString();
}

QVariantList TopAppController::filesToVariant() const {
  QVariantList list;
  for (const top::FoundFile& f : last_.files) {
    QVariantMap m;
    m.insert("fileName", f.fileName);
    m.insert("recognized", f.recognized);
    m.insert("note", f.recognized
        ? QString("모듈 %1 · 인스턴스 %2").arg(f.moduleName, f.instanceName)
        : QString("인식되지 않는 파일명 형식"));
    list.append(m);
  }
  return list;
}

QVariantList TopAppController::errorsToVariant() const {
  QVariantList list;
  for (const top::SourceError& e : last_.errors) {
    QVariantMap m;
    m.insert("where", e.whereText());
    m.insert("cause", e.cause);
    m.insert("action", e.action);
    toolbox::ErrorTarget target = toolbox::ErrorTarget::ExcelFile;
    if (e.cause.contains("260") || e.cause.contains("권한") ||
        e.cause.contains("열려")) {
      target = toolbox::ErrorTarget::Environment;
    } else if (e.cause.contains("모듈명")) {
      target = toolbox::ErrorTarget::Settings;
    }
    m.insert("hint", toolbox::errorBadge(target));
    list.append(m);
  }
  return list;
}
