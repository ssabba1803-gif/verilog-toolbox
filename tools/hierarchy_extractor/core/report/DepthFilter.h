#pragma once
#include "../types/HierarchyTypes.h"
#include "../types/ResultTypes.h"

namespace hv {

// maxDepth < 0 이면 전체 노드, 0 이상이면 depth <= maxDepth 노드만(순서 유지).
std::vector<HierarchyNode> nodesWithinDepth(const HierarchyResult& result,
                                            int maxDepth);
int countWithinDepth(const HierarchyResult& result, int maxDepth);

}  // namespace hv
