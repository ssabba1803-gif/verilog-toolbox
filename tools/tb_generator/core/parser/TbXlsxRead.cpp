#include "parser/TbXlsxInternal.h"
#include <QFileInfo>
#include <QSet>
#include "ErrorHint.h"
#include "ReservedKeywords.h"
#include "parser/TbPortDepth.h"
#include "parser/TbXlsxCells.h"
#ifdef TG_HAS_OPENXLSX
#include <OpenXLSX.hpp>
namespace tb {
namespace {
constexpr int kMaxRows = 20000;

QString rowError(const QString& fileName, int row, const QString& col,
                 const QString& cause, const QString& solution) {
  return toolbox::formatError(
      toolbox::ErrorTarget::ExcelFile,
      QString("%1 %2행 %3열").arg(fileName).arg(row).arg(col),
      cause, solution);
}

bool validPortName(const QString& name) {
  if (name.isEmpty()) { return false; }
  const QChar first = name.at(0);
  const bool firstOk =
      (first >= QLatin1Char('A') && first <= QLatin1Char('Z')) ||
      (first >= QLatin1Char('a') && first <= QLatin1Char('z')) ||
      first == QLatin1Char('_');
  if (!firstOk) { return false; }
  for (const QChar c : name) {
    const bool okChar =
        (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
        (c >= QLatin1Char('a') && c <= QLatin1Char('z')) ||
        (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
        c == QLatin1Char('_') || c == QLatin1Char('$');
    if (!okChar) { return false; }
  }
  return true;
}

}  // namespace

QString moduleFromStem(const QString& path) {
  QString stem = QFileInfo(path).completeBaseName();
  const int pos = stem.indexOf("_ports", 0, Qt::CaseInsensitive);
  if (pos > 0) { stem = stem.left(pos); }
  QString out;
  for (const QChar c : stem) {
    const bool okChar = (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
        (c >= QLatin1Char('a') && c <= QLatin1Char('z')) ||
        (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
        c == QLatin1Char('_');
    out += okChar ? c : QLatin1Char('_');
  }
  if (out.isEmpty()) { return QStringLiteral("dut"); }
  const QChar first = out.at(0);
  const bool letter = first.isLetter() || first == QLatin1Char('_');
  if (!letter) { out.prepend(QStringLiteral("m_")); }
  return out;
}

bool readPorts(OpenXLSX::XLWorksheet& ws, const QString& fileName,
               TbDesign& out, QString& error) {
  if (ws.rowCount() > static_cast<uint32_t>(kMaxRows)) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile, fileName,
        QString("시트 행이 %1행 상한을 넘었습니다.").arg(kMaxRows),
        "Ports 시트는 20,000행 이하만 읽습니다.");
    return false;
  }
  QSet<QString> seen;
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r == 1) { continue; }
    const QStringList cells = tbRowTexts(row, 3);
    const QString dir = tbCellAt(cells, 1).trimmed().toLower();
    const QString depth = tbCellAt(cells, 2).trimmed();
    const QString name = tbCellAt(cells, 3).trimmed();
    if (name.isEmpty()) { continue; }
    if (!validPortName(name)) {
      error = rowError(fileName, r, "C",
                       QString("Signal Name '%1'이(가) Verilog 식별자가 "
                               "아닙니다.").arg(name),
                       "영문·밑줄로 시작하고 영문·숫자·밑줄·$만 쓰세요.");
      return false;
    }
    if (toolbox::isVerilogKeyword(name.toStdString())) {
      error = rowError(fileName, r, "C",
                       QString("Signal Name '%1'이(가) Verilog "
                               "예약어입니다.").arg(name),
                       "예약어가 아닌 포트 이름으로 고치세요.");
      return false;
    }
    if (seen.contains(name)) {
      error = rowError(fileName, r, "C",
                       QString("Signal Name '%1'이(가) 중복입니다.")
                           .arg(name),
                       "포트 이름은 서로 달라야 합니다.");
      return false;
    }
    seen.insert(name);
    TbPort port;
    port.name = name;
    port.direction = dir;
    if (dir != "input" && dir != "output" && dir != "inout") {
      error = rowError(fileName, r, "A",
                       QString("Direction '%1'은(는) 허용되지 않습니다.")
                           .arg(tbCellAt(cells, 1).trimmed()),
                       "input 또는 output을 입력하세요(5열 Ports 형식).");
      return false;
    }
    if (!parseBitDepth(depth, port.width, port.widthKnown, port.widthExpr)) {
      error = rowError(fileName, r, "B",
                       QString("Bit Depth '%1'을(를) 해석할 수 없습니다.")
                           .arg(depth),
                       "숫자(8), 범위([7:0]), 또는 폭 식(WIDTH)을 "
                       "입력하세요.");
      return false;
    }
    if (!port.widthKnown) { out.addParametersFrom(port.widthExpr); }
    out.ports.append(port);
  }
  if (!out.ports.isEmpty()) { return true; }
  error = toolbox::formatError(
      toolbox::ErrorTarget::ExcelFile, fileName,
      "Ports 시트에 포트가 한 개도 없습니다.",
      "Port Extractor로 저장한 5열 Ports .xlsx인지 확인하세요.");
  return false;
}
}  // namespace tb
#endif
