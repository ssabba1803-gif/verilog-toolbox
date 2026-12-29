#pragma once

// 통합 앱 공통 메타 정보. 셸·문서·CLI가 같은 값을 참조한다.
namespace toolbox {
inline constexpr const char* kAppName = "Verilog Toolbox";
inline constexpr const char* kVersion = "1.0.0";
inline constexpr const char* kOrgName = "SolSol";
// 연접 항목을 분해할 수 없을 때 '연접 분해' 시트·UI·검증에 쓰는 표시.
inline constexpr const char* kConcatUndecomposable = "분해 불가";
}  // namespace toolbox
