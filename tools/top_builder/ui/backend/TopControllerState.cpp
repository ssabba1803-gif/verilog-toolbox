#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>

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
    list.append(m);
  }
  return list;
}

void TopAppController::pushUi() {
  int recognized = 0;
  for (const top::FoundFile& f : last_.files) {
    if (f.recognized) { recognized += 1; }
  }
  const QString folderName = folderPath_.isEmpty()
      ? QString() : QFileInfo(folderPath_).fileName();
  QVariantMap map;
  map.insert("hasFolder", hasFolder_);
  map.insert("folderPath", QDir::fromNativeSeparators(folderPath_));
  map.insert("folderName", folderName);
  map.insert("files", filesToVariant());
  map.insert("fileCount", static_cast<int>(last_.files.size()));
  map.insert("recognizedCount", recognized);
  map.insert("unrecognizedCount",
             static_cast<int>(last_.files.size()) - recognized);
  map.insert("topName", topName_);
  map.insert("topNameError", topNameError_);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("errors", errorsToVariant());
  map.insert("errorCount", static_cast<int>(last_.errors.size()));
  map.insert("errorDialogOpen", errorDialogOpen_);
  map.insert("codeReady",
             last_.ok && topNameError_.isEmpty() && !code_.isEmpty());
  map.insert("codeText", code_);
  map.insert("portCount", last_.portCount);
  map.insert("wireCount", last_.wireCount);
  map.insert("instanceCount", last_.instanceCount);
  map.insert("paramCount", static_cast<int>(last_.params.size()));
  map.insert("suggestedSaveUrl", suggestedSaveUrl());
  map.insert("warningCount", static_cast<int>(last_.warnings.size()));
  map.insert("warnings", warningsToVariant());
  map.insert("autoMatchRun", last_.autoMatchRun);
  map.insert("autoMatched", last_.autoMatched);
  map.insert("autoUnresolved", last_.autoUnresolved);
  map.insert("autoNotes", last_.autoNotes);
  map.insert("suggestedSvgUrl", suggestedExportUrl(".svg"));
  map.insert("suggestedConstraintUrl", suggestedExportUrl(".sdc"));
  map.insert("stubFolderUrl",
             folderPath_.isEmpty() ? QString()
                 : QUrl::fromLocalFile(folderPath_).toString());
  ui_ = map;
  emit uiChanged();
}
