#pragma once
#include <QString>

namespace top {

// Verilog-2001 예약어인가.
bool isVerilogKeyword(const QString& word);

// 모듈명·인스턴스명·네트명으로 쓸 수 있는 단순 식별자인가(키워드 제외).
bool isVerilogIdentifier(const QString& word);

}  // namespace top
