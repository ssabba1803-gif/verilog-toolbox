#pragma once
#include <QString>
#include <QStringList>

namespace mem {

// Verilog-2001 예약어인가.
bool isKeyword(const QString& word);

// 영문/숫자/_/$ 모양이고 키워드가 아닌 식별자인가.
bool isIdentifier(const QString& word);

// 10진 숫자만으로 되어 있는가(빈 문자열은 false).
bool isAllDigits(const QString& s);

// 쉼표·세미콜론·공백으로 토큰을 나눈다(빈 토큰 제외).
QStringList splitTokens(const QString& s);

// 설정 이름 비교용: 앞뒤 공백 제거, 소문자, 연속 공백 하나로.
QString normalizeKey(const QString& s);

}  // namespace mem
