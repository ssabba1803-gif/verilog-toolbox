#pragma once
#include <QString>

namespace top {

// Bit Depth 열의 폭 식이 생성 Verilog 범위 [식-1:0] 안에서 안전한지 검사한다.
// 허용: 영문/숫자/_/$ 식별자, 정수, + - * / ( ), $clog2(...).
// 상수식은 값이 1 이상이어야 하고(0, -1, 2-3 등 거부), 나눗셈 0·오버플로·
// 토큰이 붙은 식("8 8", "W I D T H")은 거부한다.
bool bitDepthExprOk(const QString& expr);

}  // namespace top
