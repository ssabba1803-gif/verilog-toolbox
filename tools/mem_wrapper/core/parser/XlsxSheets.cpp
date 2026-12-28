#include "parser/XlsxInternal.h"
#ifdef MEM_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include "XlsxCellValue.h"
#include "parser/TextCheck.h"

namespace mem {
namespace xdetail {
namespace {

constexpr uint32_t kMaxRows = 20000;
// 기존 Mem 표기: Error 셀은 빈 문자열, Boolean은 TRUE/FALSE.
constexpr toolbox::XlsxCellOptions kOpt{15, false, true};

}  // namespace

QStringList rowTexts(OpenXLSX::XLRow& row, int maxCol) {
  return toolbox::xlsxRowTexts(row, maxCol, kOpt);
}

bool allEmpty(const QStringList& cells) {
  for (const QString& c : cells) {
    if (!c.trimmed().isEmpty()) { return false; }
  }
  return true;
}

QString cellAt(const QStringList& cells, int column) {
  return toolbox::xlsxRowTextAt(cells, column);
}

bool rowCapOk(OpenXLSX::XLWorksheet& ws, const QString& file,
              QVector<SourceError>& errors) {
  if (ws.rowCount() <= kMaxRows) { return true; }
  errors << excelErr(file, 0, QString(),
      QString("시트 행이 %1행 상한을 넘었습니다.").arg(kMaxRows),
      "필요한 행만 남기고 저장한 뒤 다시 여세요.");
  return false;
}

}  // namespace xdetail
}  // namespace mem
#endif
