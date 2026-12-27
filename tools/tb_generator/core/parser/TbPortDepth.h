#pragma once
#include <QString>

namespace tb {

// Bit Depth 셀 텍스트를 해석한다: "8" → width 8, "[7:0]" → 8,
// 그 밖의 식("WIDTH", "datawith*2") → widthKnown=false, widthExpr=원문.
// 빈 문자열은 false.
bool parseBitDepth(const QString& text, int& width, bool& widthKnown,
                   QString& widthExpr);

}  // namespace tb
