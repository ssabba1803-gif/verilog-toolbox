#include "parser/XlsxRead.h"
#include "parser/XlsxInternal.h"
#ifdef ADG_HAS_OPENXLSX
#include <string>
#include <vector>
#include "XlsxCellValue.h"

namespace apb_demux {
namespace xldetail {
namespace {

constexpr int kMaxRows = 20000;
constexpr int kMaxCols = 20;
constexpr toolbox::XlsxCellOptions kOpt{15, false, true};

QString normHeader(const QString& text) {
  QString out;
  const QString low = text.trimmed().toLower();
  for (const QChar c : low) {
    if (c.isLetterOrNumber()) { out.append(c); }
  }
  return out;
}

QString cellAt(const QStringList& cells, int index) {
  if (index < 0 || index >= cells.size()) { return QString(); }
  return cells.at(index).trimmed();
}

}  // namespace

bool Columns::complete() const {
  return subTop >= 0 && algorithm >= 0 && base >= 0 && end >= 0;
}

Issue makeFileIssue(const QString& file, const QString& cause,
                    const QString& action, toolbox::ErrorTarget target) {
  Issue e;
  e.file = file;
  e.message = cause;
  e.cause = cause;
  e.action = action;
  e.target = target;
  return e;
}

Columns mapColumns(const QStringList& cells) {
  Columns c;
  for (int i = 0; i < cells.size(); ++i) {
    const QString h = normHeader(cells.at(i));
    if (h == QLatin1String("subtop") && c.subTop < 0) { c.subTop = i; }
    if (h == QLatin1String("algorithm") && c.algorithm < 0) {
      c.algorithm = i;
    }
    if (h == QLatin1String("base") && c.base < 0) { c.base = i; }
    if (h == QLatin1String("end") && c.end < 0) { c.end = i; }
    if ((h == QLatin1String("description") || h == QLatin1String("desc")) &&
        c.desc < 0) {
      c.desc = i;
    }
  }
  return c;
}

void appendRows(OpenXLSX::XLWorksheet& ws, const Columns& cols, int headerRow,
                QVector<RawRow>& out) {
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r <= headerRow) { continue; }
    const QStringList cells = toolbox::xlsxRowTexts(row, kMaxCols, kOpt);
    RawRow rr;
    rr.excelRow = r;
    rr.subTop = cellAt(cells, cols.subTop);
    rr.algorithm = cellAt(cells, cols.algorithm);
    rr.baseText = cellAt(cells, cols.base);
    rr.endText = cellAt(cells, cols.end);
    rr.description = cellAt(cells, cols.desc);
    const bool empty = rr.subTop.isEmpty() && rr.algorithm.isEmpty() &&
                       rr.baseText.isEmpty() && rr.endText.isEmpty() &&
                       rr.description.isEmpty();
    if (empty) { continue; }
    out.append(rr);
  }
}

bool findAndRead(OpenXLSX::XLDocument& doc, const QString& file,
                 RawSheet& out) {
  auto wb = doc.workbook();
  const std::vector<std::string> names = wb.worksheetNames();
  for (const std::string& rawName : names) {
    auto ws = wb.worksheet(rawName);
    QStringList head;
    int headerRow = 0;
    for (int r = 1; r <= 3; ++r) {
      auto row = ws.row(static_cast<uint32_t>(r));
      const QStringList cells = toolbox::xlsxRowTexts(row, kMaxCols, kOpt);
      if (mapColumns(cells).complete()) {
        head = cells;
        headerRow = r;
        break;
      }
    }
    const Columns cols = mapColumns(head);
    if (!cols.complete()) { continue; }
    if (ws.rowCount() > static_cast<uint32_t>(kMaxRows)) {
      out.hasFileIssue = true;
      out.fileIssue = makeFileIssue(file,
          QString("시트 행 수가 %1행 상한을 넘었습니다.").arg(kMaxRows),
          QStringLiteral("필요한 행만 남기고 저장한 뒤 다시 열어 주세요."),
          toolbox::ErrorTarget::ExcelFile);
      return false;
    }
    out.sheetName = QString::fromStdString(rawName).trimmed();
    appendRows(ws, cols, headerRow, out.rows);
    return true;
  }
  out.hasFileIssue = true;
  out.fileIssue = makeFileIssue(file,
      QStringLiteral("SubTop·Algorithm·BASE·END 헤더가 있는 시트를 찾지 "
                     "못했습니다."),
      QStringLiteral("[Excel 템플릿 다운로드]로 받은 양식을 쓰거나 첫 행에 "
                     "SubTop, Algorithm, BASE, END, Description 열을 "
                     "넣으세요."),
      toolbox::ErrorTarget::ExcelFile);
  return false;
}

}  // namespace xldetail
}  // namespace apb_demux
#endif
