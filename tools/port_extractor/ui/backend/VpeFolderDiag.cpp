#include "backend/VpeFolderController.h"
#include <QFileInfo>
#include <QStringList>
#include "DiagFormat.h"
#include "DiagKorean.h"
#include "ErrorHint.h"

QString VpeFolderController::shortReason(const std::string& code,
                                         const std::string& msg,
                                         int line) const {
  QString cause = toolbox::koreanDiagCause(QString::fromStdString(code),
                                           QString::fromStdString(msg));
  if (cause.size() > 42) { cause = cause.left(41) + QStringLiteral("…"); }
  if (line > 0) { cause += QStringLiteral(" (%1행)").arg(line); }
  return cause;
}

QString VpeFolderController::failedLine(
    const vpe::BatchItemResult& item) const {
  const QFileInfo fi(QString::fromStdString(item.input));
  const QString where = toolbox::whereOf(fi.fileName(), item.line, item.column);
  if (item.kind == "env") {
    return toolbox::formatDiagDetail(
        toolbox::errorBadge(toolbox::ErrorTarget::Environment), where,
        QString::fromStdString(item.error), QString(), QString(),
        QStringLiteral("출력 폴더 권한과 Excel 파일 잠김 여부를 확인하세요"));
  }
  const QString cause = toolbox::koreanDiagCause(
      QString::fromStdString(item.code), QString::fromStdString(item.error));
  const QString fix = item.hint.empty()
      ? QStringLiteral("해당 파일의 코드 줄과 최상위 모듈을 확인하세요")
      : QString::fromStdString(item.hint);
  QString out = toolbox::formatDiagDetail(
      toolbox::errorBadge(toolbox::ErrorTarget::VerilogCode), where, cause,
      QString::fromStdString(item.error),
      QString::fromStdString(item.snippet), fix);
  if (item.errorCount > 1) {
    out += QStringLiteral("  (오류 %1건 중 첫 번째)").arg(item.errorCount);
  }
  return out;
}

QString VpeFolderController::failedLines(
    const vpe::BatchResult& res) const {
  QStringList lines;
  for (const vpe::BatchItemResult& it : res.items) {
    if (!it.ok) { lines << failedLine(it); }
  }
  return lines.join("\n\n");
}

namespace {
QString withExtra(QString base, int count) {
  if (count > 1) { base += QStringLiteral(" 외 %1건").arg(count - 1); }
  return base;
}
}  // namespace

void VpeFolderController::applyItemStatus(
    Item& it, const vpe::BatchItemResult& r) const {
  if (!r.ok) {
    const QString line =
        withExtra(shortReason(r.code, r.error, r.line), r.errorCount);
    it.status = "fail";
    it.statusText =
        it.statusText.isEmpty() ? line : it.statusText + " / " + line;
    return;
  }
  const bool warn = r.warningCount > 0;
  if (warn && it.status != "fail") {
    const QString line = withExtra(
        shortReason(r.warningCode, r.warning, r.warningLine), r.warningCount);
    it.status = "warn";
    it.statusText =
        it.statusText.isEmpty() ? line : it.statusText + " / " + line;
    return;
  }
  if (warn) { return; }
  if (it.status.isEmpty()) { it.status = "ok"; }
}

void VpeFolderController::applyBatchStatuses(const vpe::BatchResult& res) {
  for (const vpe::BatchItemResult& r : res.items) {
    for (Item& it : items_) {
      if (it.path.toStdString() != r.input) { continue; }
      applyItemStatus(it, r);
    }
  }
}
