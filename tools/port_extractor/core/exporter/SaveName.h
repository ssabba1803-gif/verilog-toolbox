#pragma once
#include <string>
#include "../types/ExtractResult.h"

namespace vpe {
// Windows 파일명 금지 문자(\\ / : * ? " < > |)를 _로 바꾼다.
std::string sanitizeFileStem(const std::string& raw);
// 선택된 Top 인스턴스 경로를 저장 이름으로 쓸 수 있게 바꿔 돌려준다.
// Top 연동이 없거나 인스턴스가 없으면 빈 문자열.
std::string topInstanceStem(const ExtractResult& result);
// 기본 저장 이름(확장자 없음): Top 인스턴스 → 입력파일_ports 순.
std::string saveBaseName(const ExtractResult& result);
}  // namespace vpe
