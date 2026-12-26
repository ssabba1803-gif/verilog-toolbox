#pragma once
#include <QString>
#include <QStringList>
#include <cstdint>

namespace OpenXLSX {
class XLRow;
class XLWorksheet;
}

namespace top {

// Ports 시트 읽기 상한(1-based 마지막 행). 이 뒤 행 노드가 있으면 오류다.
inline constexpr int kPortsReadRowCap = 20000;

// 셀 하나를 문자열로 읽는다(저장된 Excel 형식과 무관하게). 트림은 호출부에서.
QString cellText(OpenXLSX::XLWorksheet& sheet, uint32_t row, uint16_t col);

// 행 하나의 셀 값을 왼쪽부터 순서대로 읽는다(큰 시트 O(행²) 회피).
QStringList sheetRowTexts(OpenXLSX::XLRow& row, int maxCol);
QString rowTextAt(const QStringList& cells, int column);

// 시트의 마지막 사용 행 번호(마지막 행 노드, 상한 없음).
uint32_t sheetRowCount(OpenXLSX::XLWorksheet& sheet);

// 시트의 마지막 사용 행 번호(1-based). cap을 넘지 않는다.
int sheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap);

}  // namespace top
