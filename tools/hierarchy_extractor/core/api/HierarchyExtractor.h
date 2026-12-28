#pragma once
#include "../types/ProgressTypes.h"
#include "../types/ResultTypes.h"
#include "../types/ScanConfig.h"

namespace hv {

// Scan -> slang elaboration -> hierarchy nodes / diagnostics / unconnected.
HierarchyResult extractHierarchy(const ScanConfig& cfg);

// 같은 추출을 진행 콜백·취소 확인과 함께 실행한다(UI 워커 스레드용).
// 취소되면 result.cancelled = true 로 이른 반환한다.
HierarchyResult extractHierarchy(const ScanConfig& cfg,
                                 const ExtractCallbacks& cb);

}  // namespace hv
