#pragma once
#include <QString>
#include <cstdint>

namespace OpenXLSX {
class XLWorksheet;
}

namespace top {

// 셀 하나를 문자열로 읽는다(저장된 Excel 형식과 무관하게). 트림은 호출부에서.
QString cellText(OpenXLSX::XLWorksheet& sheet, uint32_t row, uint16_t col);

// 시트의 마지막 사용 행 번호(1-based). cap을 넘지 않는다.
int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap);

}  // namespace top
