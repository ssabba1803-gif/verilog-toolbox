#pragma once
#include <QString>

namespace top {
namespace pathdetail {

// 문자열이 ASCII뿐인가.
bool isAsciiText(const QString& text);

// Windows에서 CP949(ANSI)로 손실 없이 표현할 수 있는가.
// 그 외 플랫폼은 항상 true.
bool cp949Encodable(const QString& text);

// Windows 8.3 짧은 경로 중 ASCII인 것. 없으면 빈 문자열.
// 그 외 플랫폼은 빈 문자열.
QString shortAsciiPath(const QString& path);

}  // namespace pathdetail
}  // namespace top
