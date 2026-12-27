#pragma once
#include <QString>
#include <QStringList>

namespace OpenXLSX {
class XLRow;
}

namespace tb {

// 행 하나의 셀 값을 왼쪽부터 순서대로 읽는다(큰 시트 O(행²) 회피).
QStringList tbRowTexts(OpenXLSX::XLRow& row, int maxCol);
QString tbCellAt(const QStringList& cells, int column);

}  // namespace tb
