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

// 두 경로가 같은 볼륨(드라이브·네트워크 공유)에 있는가.
// Windows에서 볼륨을 판별하지 못하면 false, 그 외 플랫폼은 항상 true.
bool sameVolume(const QString& a, const QString& b);

// ASCII 임시 폴더 고르기(테스트용 순수 함수): tempPath가 ASCII면 그대로,
// 아니면 8.3 ASCII 짧은 경로, 둘 다 ASCII가 아니면 빈 문자열.
QString pickAsciiBase(const QString& tempPath, const QString& shortPath);

// 다른 엔진(좁은 경로를 ANSI로 해석하는 slang 등)에 넘길 ASCII 임시 폴더.
// Windows에서 한글이면 8.3 짧은 경로, 없으면 빈 문자열. 그 외 OS는 tempPath.
QString asciiTempBase();

// QTemporaryDir 템플릿 "<ASCII 임시 폴더>/vt_<name>_XXXXXX".
// ASCII 임시 폴더가 없으면 QDir::tempPath() 아래에 만든다.
QString tempDirTemplate(const QString& name);

}  // namespace pathdetail
}  // namespace top
