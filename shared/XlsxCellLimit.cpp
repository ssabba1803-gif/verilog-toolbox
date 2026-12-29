#include "XlsxCellLimit.h"

namespace toolbox {

bool xlsxCellTextFits(const QString& text) {
  return text.size() <= kExcelCellMaxChars;
}

QString xlsxCellLimitMessage(const QString& where, int chars) {
  return QStringLiteral(
      "Excel 셀 문자열이 한도(%1자)를 넘습니다: %2 (%3자). 내용을 줄인 뒤 "
      "다시 시도하세요.")
      .arg(kExcelCellMaxChars)
      .arg(where)
      .arg(chars);
}

}  // namespace toolbox
