#pragma once
#include <ctime>
#include <string>

namespace vpe {
std::string formatStamp(const std::tm& tm);
std::string formatDisplay(const std::tm& tm);
std::string nowStamp();
std::string nowDisplay();
// milliseconds + PID + 랜덤 hex로 고유 디렉터리를 실제로 만든다.
// 생성에 성공한 새 디렉터리 경로만 돌려주고, 실패하면 빈 문자열이다.
std::string makeUniqueTempDir(const std::string& base);
// 충돌하지 않는 임시 파일 이름(확장자 포함). ms + PID + 랜덤 hex.
std::string uniqueTempName(const std::string& ext);
}  // namespace vpe
