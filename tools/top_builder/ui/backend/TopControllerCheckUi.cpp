#include "backend/TopAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include "backend/TopCheckUtil.h"
#include "validator/ConnectionCheck.h"

void TopAppController::fillCheckUi(QVariantMap& map) const {
  const top::ConnectionSummary sum = top::checkConnections(last_);
  const QVariantList edited = checkui::editedRowsToVariant(rowEdits_, last_);
  int fileCount = 0;
  QString singleFile;
  for (auto it = rowEdits_.constBegin(); it != rowEdits_.constEnd(); ++it) {
    if (it.value().isEmpty()) { continue; }
    ++fileCount;
    singleFile = it.key();
  }
  QString suggested;
  if (fileCount == 1) {
    const QString base = QFileInfo(singleFile).completeBaseName();
    suggested = QUrl::fromLocalFile(
        QDir(folderPath_).filePath(base + "_edited.xlsx")).toString();
  }
  map.insert("connectionItems",
             checkui::issuesToVariant(last_, checkFilter_));
  map.insert("connectionAllCount",
             static_cast<int>(sum.issues.size()));
  map.insert("unconnectedCount", sum.unconnected);
  map.insert("checkErrorCount", sum.errors);
  map.insert("checkFilter", checkFilter_);
  map.insert("connectionClean",
             sum.issues.isEmpty() && !last_.sources.isEmpty());
  map.insert("editCount", static_cast<int>(edited.size()));
  map.insert("editedFileCount", fileCount);
  map.insert("editedRows", edited);
  map.insert("canSaveEdits", !edited.isEmpty());
  map.insert("editSaveSuggestedUrl", suggested);
}
