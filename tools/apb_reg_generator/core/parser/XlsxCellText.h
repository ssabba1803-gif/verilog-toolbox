#pragma once
#include <QString>
#include <cstdint>

namespace OpenXLSX {
class XLWorksheet;
}

namespace apb {

// 시트 읽기 상한(1-based 마지막 행). 이 뒤 행 노드가 있으면 reader가 오류를 낸다.
inline constexpr int kSheetReadRowCap = 10000;

// Reads one cell as trimmed-free text, regardless of its stored Excel type.
QString cellText(OpenXLSX::XLWorksheet& sheet, const QString& ref);

// Returns the sheet's last used row number (last row node), uncapped.
uint32_t sheetRowCount(OpenXLSX::XLWorksheet& sheet);

// Returns the used row count of the sheet, capped at cap (1-based last row).
int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap);

}  // namespace apb
