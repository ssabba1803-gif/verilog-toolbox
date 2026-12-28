#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include <QStringList>
#include "DiagFormat.h"
#include "DiagKorean.h"

QString VpeFolderController::warningLine(
    const vpe::BatchItemResult& item) const {
  const QFileInfo fi(QString::fromStdString(item.input));
  const QString where = toolbox::whereOf(fi.fileName(), item.warningLine, 0);
  const QString cause = toolbox::koreanDiagCause(
      QString::fromStdString(item.warningCode),
      QString::fromStdString(item.warning));
  const QString fix = item.warningHint.empty()
      ? QStringLiteral("경고 원인을 확인하세요")
      : QString::fromStdString(item.warningHint);
  QString out = toolbox::formatDiagDetail(QStringLiteral("[경고]"), where,
      cause, QString::fromStdString(item.warning),
      QString::fromStdString(item.warningSnippet), fix);
  if (item.warningCount > 1) {
    out += QStringLiteral("  (경고 %1건 중 첫 번째)").arg(item.warningCount);
  }
  return out;
}

QString VpeFolderController::warningLines(
    const vpe::BatchResult& res) const {
  QStringList lines;
  for (const vpe::BatchItemResult& it : res.items) {
    if (it.ok && it.warningCount > 0) { lines << warningLine(it); }
  }
  return lines.join("\n\n");
}
