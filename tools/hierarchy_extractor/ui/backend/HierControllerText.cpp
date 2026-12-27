#include "backend/HierAppController.h"
#include <QStringList>
#include "DiagKorean.h"
#include "ErrorHint.h"
#include "report/ReportBook.h"

QStringList HierAppController::toVariantList(
    const std::vector<std::string>& items) {
  QStringList out;
  for (const std::string& s : items) {
    out.push_back(QString::fromStdString(s));
  }
  return out;
}

QStringList HierAppController::summaryLines() const {
  QStringList out;
  if (!result_.ok) { return out; }
  const hv::ReportBook book = hv::buildReportBook(result_);
  for (const hv::SheetModel& sheet : book.sheets) {
    if (sheet.name != "요약·점검") { continue; }
    for (const auto& row : sheet.rows) {
      QString line = QString::fromStdString(row.empty() ? "" : row[0]);
      if (row.size() > 1) { line += " : " + QString::fromStdString(row[1]); }
      if (row.size() > 2 && !row[2].empty()) {
        line += "  (" + QString::fromStdString(row[2]) + ")";
      }
      out.push_back(line);
    }
  }
  return out;
}

QStringList HierAppController::unconnectedRows() const {
  QStringList out;
  if (!result_.ok) { return out; }
  const hv::ReportBook book = hv::buildReportBook(result_);
  for (const hv::SheetModel& sheet : book.sheets) {
    if (sheet.name != "미연결 파일") { continue; }
    for (const auto& row : sheet.rows) {
      if (row.size() < 5) { continue; }
      out.push_back(QString::fromStdString(row[0]) + "  |  " +
                    QString::fromStdString(row[1]) + "  |  " +
                    QString::fromStdString(row[2]) + "  |  " +
                    QString::fromStdString(row[3]) + " B  |  " +
                    QString::fromStdString(row[4]));
    }
  }
  return out;
}

QVariantList HierAppController::diagItems() const {
  QVariantList out;
  for (const hv::DiagnosticItem& d : result_.diagnostics) {
    const QString where = QStringLiteral("[") +
        QString::fromStdString(d.severity) + QStringLiteral("] ") +
        QString::fromStdString(d.file) + ":" +
        QString::number(d.line) + ":" + QString::number(d.column) + " (" +
        QString::fromStdString(d.code) + ")";
    const QString cause = toolbox::koreanDiagCause(
        QString::fromStdString(d.code), QString::fromStdString(d.message));
    const QString solve = d.severity == "ERROR"
        ? QStringLiteral("해당 파일·줄의 문법을 고친 뒤 [다시 추출]을 누르세요.")
        : QStringLiteral("경고 항목을 확인하세요(추출은 계속 진행됩니다).");
    out.push_back(toolbox::formatError(toolbox::ErrorTarget::VerilogCode,
                                       where, cause, solve));
  }
  return out;
}

QString HierAppController::syntaxSummary() const {
  if (!hasSyntax_) { return QString(); }
  return QStringLiteral("검사 %1파일 · 오류 %2 · 경고 %3 · %4 ms")
      .arg(syntax_.filesChecked)
      .arg(syntax_.errorCount)
      .arg(syntax_.warningCount)
      .arg(QString::number(syntax_.elapsedMs, 'f', 1));
}
