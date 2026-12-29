#ifdef TOP_HAS_OPENXLSX
#include "parser/WorkbookInternal.h"
#include "parser/RowValidator.h"
#include "parser/TokenRules.h"
#include "parser/XlsxCell.h"

namespace top {
namespace wbdetail {
namespace {

bool rowAllEmpty(const InputRow& row) {
  return row.direction.isEmpty() && row.bitDepth.isEmpty() &&
         row.signal.isEmpty() && row.topNet.isEmpty() &&
         row.topType.isEmpty();
}

QString columnLetter(int col) {
  QString s;
  int n = col;
  while (n > 0) {
    const int r = (n - 1) % 26;
    s.prepend(QChar('A' + r));
    n = (n - 1) / 26;
  }
  return s;
}

// 구 FPGA_RSTN 열: 1~4는 "<signal>N"으로, rfstn 이름은 그대로 둔다.
QString legacyRstnValue(const QString& raw, const QString& signal) {
  const QString t = raw.trimmed();
  if (t.size() == 1 && t.at(0) >= '1' && t.at(0) <= '4') {
    return signal + t;
  }
  return t;
}

// 구 COND/FPGA_COND 열: ASIC_ONLY/ifndef/USE_FPGA 표시는 NO_PORT로 옮긴다.
QString legacyCondValue(const QString& raw) {
  const QString t = raw.trimmed().toLower();
  if (t == "asic_only" || t == "ifndef" || t == "off" || t == "-") {
    return QStringLiteral("NO_PORT");
  }
  if (t.contains("use_fpga")) { return QStringLiteral("NO_PORT"); }
  return QString();
}

void readMacroCell(const QStringList& cells, const InputRow& input,
                   const MacroColumn& m, InputRow& out) {
  QString v = rowTextAt(cells, m.col).trimmed();
  if (v.isEmpty() && m.mode == 0) {
    // 조건 열이 있는 시트는 빈칸을 허용하지 않는다(검증에서 오류로 검출).
    CondCell blank;
    blank.macro = m.macro;
    blank.col = columnLetter(m.col);
    out.conds.append(blank);
    return;
  }
  if (v.isEmpty()) { return; }
  if (m.mode == 1) { v = legacyRstnValue(v, input.signal); }
  if (m.mode == 2) { v = legacyCondValue(v); }
  if (v.isEmpty()) { return; }
  CondCell c;
  c.macro = m.macro;
  c.col = columnLetter(m.col);
  c.raw = v;
  out.conds.append(c);
}

}  // namespace

void readOneWorkbookRow(OpenXLSX::XLRow& row, int r, const QString& fileName,
                        const WorkbookColumns& cols, ModuleSource& out,
                        QVector<SourceError>& errors) {
  const QStringList cells = sheetRowTexts(row, 24);
  InputRow input;
  input.excelRow = r;
  input.direction = rowTextAt(cells, 1).trimmed();
  input.bitDepth = rowTextAt(cells, 2).trimmed();
  input.signal = rowTextAt(cells, 3).trimmed();
  input.topNet = rowTextAt(cells, 4).trimmed();
  input.topType = rowTextAt(cells, 5).trimmed();
  if (cols.checkCol > 0) {
    input.checkNote = rowTextAt(cells, cols.checkCol).trimmed();
  }
  for (const MacroColumn& m : cols.macros) {
    readMacroCell(cells, input, m, input);
  }
  if (rowAllEmpty(input)) { return; }
  validateRow(input, fileName, errors);
  out.rows.append(input);
}

}  // namespace wbdetail
}  // namespace top
#endif
