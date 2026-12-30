#pragma once
#include <QString>
#include <QStringList>

namespace stub {

// 주석 문자를 공백으로 바꾼다(길이와 줄 위치는 그대로 유지).
QString maskComments(const QString& text);
// 괄호/대괄호/중괄호 깊이 0인 구분자로만 나눈다.
QStringList splitTopLevel(const QString& text, QChar sep);
QString squeeze(const QString& s);
// openPos의 '('에 대응하는 ')' 위치. 실패 시 -1.
int findMatchParen(const QString& masked, int openPos);
bool isIdent(const QString& s);
QString stripBrackets(const QString& s);

}  // namespace stub
