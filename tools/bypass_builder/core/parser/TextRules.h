#pragma once
#include <QString>
#include <QStringList>

namespace bypass {

// Verilog-2001 예약어인가.
bool isKeyword(const QString& word);

// 영문/숫자/_/$ 모양이고 키워드가 아닌 식별자인가.
bool isIdentifier(const QString& word);

// 10진 숫자만으로 되어 있는가(빈 문자열은 false).
bool isAllDigits(const QString& s);

// 폭 식에서 파라미터 이름만 순서대로 뽑는다($clog2 제외).
QStringList identifiersIn(const QString& expr);

// 줄 앞뒤 공백을 지우고 각 줄을 prefix로 들여쓴 블록 텍스트.
QString indentBlock(const QString& text, const QString& prefix);

// Bit Depth 식이 폭 식으로 안전한가(상수식이면 1 이상, 65536 이하).
bool bitDepthExprOk(const QString& expr);

}  // namespace bypass
