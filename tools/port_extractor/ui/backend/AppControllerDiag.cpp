#include "VpeAppController.h"
#include <QFileInfo>
#include <QStringList>
#include "DiagFormat.h"
#include "DiagKorean.h"
#include "ErrorHint.h"

namespace {
QString fileNameOf(const QString& path) {
  const QFileInfo fi(path);
  return fi.fileName().isEmpty() ? path : fi.fileName();
}

QString formatOne(const vpe::Diagnostic& d, bool warning) {
  QString where = toolbox::whereOf(fileNameOf(
      QString::fromStdString(d.file)), d.line, d.column);
  if (where.isEmpty()) { where = QString::fromStdString(d.file); }
  const QString cause = toolbox::koreanDiagCause(
      QString::fromStdString(d.code), QString::fromStdString(d.message));
  QString fix = QString::fromStdString(d.fixHint);
  if (fix.isEmpty()) { fix = QStringLiteral("표시된 코드 줄을 확인하세요"); }
  const QString badge = warning ? QStringLiteral("[경고]")
      : toolbox::errorBadge(toolbox::ErrorTarget::VerilogCode);
  return toolbox::formatDiagDetail(badge, where, cause,
      QString::fromStdString(d.message), QString::fromStdString(d.snippet),
      fix);
}

QString joinDiags(const QList<QString>& lines, int limit) {
  QString out;
  for (int i = 0; i < lines.size() && i < limit; ++i) {
    if (i > 0) { out += QStringLiteral("\n\n"); }
    out += lines[i];
  }
  if (lines.size() > limit) {
    out += QStringLiteral("\n\n… 외 %1건").arg(lines.size() - limit);
  }
  return out;
}
}  // namespace

QString VpeAppController::buildErrorText() {
  QList<QString> lines;
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity != vpe::Severity::Error) { continue; }
    lines << formatOne(d, false);
  }
  if (lines.isEmpty()) {
    return toolbox::formatDiagDetail(
        toolbox::errorBadge(toolbox::ErrorTarget::VerilogCode),
        fileNameOf(inputPath_), QStringLiteral("알 수 없는 분석 오류입니다."),
        QString(), QString(),
        QStringLiteral(".v 파일 문법을 확인하거나 [오류 복사]로 내용을 전달해 주세요."));
  }
  return joinDiags(lines, 8);
}

QString VpeAppController::buildWarningText() {
  QList<QString> lines;
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity != vpe::Severity::Warning) { continue; }
    lines << formatOne(d, true);
  }
  return joinDiags(lines, 6);
}
