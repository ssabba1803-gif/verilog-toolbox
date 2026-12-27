#pragma once
#include <QString>
#include <QStringList>

namespace OpenXLSX {
class XLRow;
}

namespace bypass {

// 행 하나의 셀 값을 왼쪽부터 maxCol개까지 읽는다(큰 시트 O(행²) 회피).
QStringList rowTexts(OpenXLSX::XLRow& row, int maxCol);

// 1-based 열 번호의 값. 범위 밖이면 빈 문자열.
QString cellAt(const QStringList& cells, int column);

}  // namespace bypass
