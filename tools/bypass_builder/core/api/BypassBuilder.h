#pragma once
#include <QString>
#include "types/BypassTypes.h"

namespace bypass {

// 5/6열 .xlsx를 읽어 Bypass 규칙 검증과 Verilog 코드까지 한 번에 만든다.
bool buildFromExcel(const QString& path, BypassResult& out);

// 이미 읽은 Design으로 규칙 검증과 코드 생성을 다시 한다.
bool buildFromDesign(const Design& design, BypassResult& out);

// 6열 Bypass 템플릿 .xlsx를 저장한다(design==nullptr이면 빈 양식).
bool writeTemplate(const QString& path, const Design* design, QString& error);

}  // namespace bypass
