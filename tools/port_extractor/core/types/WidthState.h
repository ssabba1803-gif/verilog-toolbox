#pragma once

namespace vpe {
// 비트 폭 계산의 내부 상태. Resolved만 숫자 폭으로 확정한다.
enum class WidthState { Resolved, Unresolved, Invalid, Unsupported };
}  // namespace vpe
