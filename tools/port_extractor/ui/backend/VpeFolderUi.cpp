#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include <QStringList>
#include "DiagKorean.h"
#include "ErrorHint.h"

QString VpeFolderController::failedLine(
    const vpe::BatchItemResult& item) const {
  const QFileInfo fi(QString::fromStdString(item.input));
  QString where = fi.fileName();
  if (item.line > 0) { where += ":" + QString::number(item.line); }
  const bool env = item.kind == "env";
  const toolbox::ErrorTarget target = env
      ? toolbox::ErrorTarget::Environment : toolbox::ErrorTarget::VerilogCode;
  const QString fix = env
      ? QStringLiteral("출력 폴더 권한과 Excel 파일 잠김 여부를 확인하세요")
      : QStringLiteral("해당 파일의 문법과 최상위 모듈을 확인하세요");
  const QString cause = env
      ? QString::fromStdString(item.error)
      : toolbox::koreanDiagCause(QString(), QString::fromStdString(item.error));
  return toolbox::formatError(target, where, cause, fix);
}

QString VpeFolderController::failedLines(
    const vpe::BatchResult& res) const {
  QStringList lines;
  for (const vpe::BatchItemResult& it : res.items) {
    if (!it.ok) { lines << failedLine(it); }
  }
  return lines.join("\n");
}

void VpeFolderController::pushUi() {
  QVariantList entries;
  int rec = 0;
  int ign = 0;
  int sel = 0;
  for (const Item& it : items_) {
    QVariantMap m;
    m["path"] = it.path;
    m["relPath"] = it.relPath;
    m["name"] = it.name;
    m["ext"] = it.ext;
    m["reason"] = it.reason;
    m["recognized"] = it.recognized;
    m["checked"] = it.checked;
    entries.append(m);
    if (it.recognized) { ++rec; } else { ++ign; }
    if (it.recognized && it.checked) { ++sel; }
  }
  QVariantMap m;
  m["hasFolder"] = !folder_.isEmpty();
  m["folder"] = folder_;
  m["folderName"] = folderName_;
  m["entries"] = entries;
  m["recognizedCount"] = rec;
  m["ignoredCount"] = ign;
  m["selectedCount"] = sel;
  m["outputDir"] = outputDir_;
  m["errorText"] = errorText_;
  m["busy"] = busy_;
  m["done"] = done_;
  m["progressText"] = progressText_;
  m["summaryText"] = summaryText_;
  m["failedText"] = failedText_;
  m["successCount"] = successCount_;
  m["failedCount"] = failedCount_;
  ui_ = m;
  emit uiChanged();
}
