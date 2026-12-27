#pragma once
#include <string>
#include <vector>
#include "tracer/SignalTypes.h"
#include "types/ResultTypes.h"

namespace sig {

// Hierarchy Extractor의 slang 캐시(hv::HierarchyResult)를 Signal Tracer
// 그래프로 옮긴다. 재파싱 없이 메모리 구조체만 변환한다.
DesignGraph graphFromHierarchy(const hv::HierarchyResult& result);

// 자동완성 후보: 그래프의 넷 이름을 정렬해 돌려준다.
std::vector<std::string> listSignalNames(const DesignGraph& g);

}  // namespace sig
