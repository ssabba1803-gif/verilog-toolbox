#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>

void TopAppController::setNotice(const QString& kind, const QString& text) {
  noticeKind_ = kind;
  noticeText_ = text;
}

void TopAppController::pushUi() {
  rebuildDiagram();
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
  map.insert("noticeText", noticeText_);
  map.insert("noticeKind", noticeKind_);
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
  map.insert("instanceTotal", last_.instanceCount);
  map.insert("moduleCount", recognized);
  map.insert("paramCount", static_cast<int>(last_.params.size()));
  map.insert("suggestedSaveUrl", suggestedSaveUrl());
  map.insert("warningCount", static_cast<int>(last_.warnings.size()));
  map.insert("warnings", warningsToVariant());
  map.insert("suggestedSvgUrl", suggestedExportUrl(".svg"));
  map.insert("suggestedConstraintUrl", suggestedExportUrl(".sdc"));
  map.insert("recentFiles", recent_.entries());
  fillCheckUi(map);
  fillVerifyUi(map);
  fillDiagramUi(map);
  const QVariantMap pm = pipeline_->toVariantMap();
  for (auto it = pm.constBegin(); it != pm.constEnd(); ++it) {
    map.insert(it.key(), it.value());
  }
  map.insert("stubFolderUrl",
             folderPath_.isEmpty() ? QString()
                 : QUrl::fromLocalFile(folderPath_).toString());
  ui_ = map;
  emit uiChanged();
}
