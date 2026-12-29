#pragma once
#include <QString>

namespace apb_demux {

// 영문/밑줄로 시작하고 영문·숫자·밑줄만 쓰는 단순 Verilog 식별자인가.
bool isSimpleIdentifier(const QString& word);

// Verilog 예약어(식별자로 쓸 수 없음)인가.
bool isReservedWord(const QString& word);

}  // namespace apb_demux
