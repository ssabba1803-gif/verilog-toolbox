#pragma once
#include <QString>
#include <QStringList>
#include <cstdint>

namespace OpenXLSX {
class XLRow;
class XLWorksheet;
}

namespace apb {

// 시트 읽기 상한(1-based 마지막 행). 이 뒤 행 노드가 있으면 reader가 오류를 낸다.
inline constexpr int kSheetReadRowCap = 10000;

// 행 하나의 셀 값을 왼쪽부터 순서대로 읽는다(큰 시트 O(행²) 회피).
QStringList sheetRowTexts(OpenXLSX::XLRow& row, int maxCol);
// 1부터 세는 열 번호로 값을 꺼낸다. 범위 밖이면 빈 문자열.
QString rowTextAt(const QStringList& cells, int column);

// Returns the sheet's last used row number (last row node), uncapped.
uint32_t sheetRowCount(OpenXLSX::XLWorksheet& sheet);

// Returns the used row count of the sheet, capped at cap (1-based last row).
int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap);

}  // namespace apb
