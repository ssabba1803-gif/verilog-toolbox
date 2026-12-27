#pragma once
#include <string>
#include "../types/ResultTypes.h"

namespace hv {

std::string treeLine(const HierarchyNode& node);
std::string buildTreeText(const HierarchyResult& result);
// maxDepth >= 0 이면 해당 깊이까지만 + 첫 줄에 표시 깊이·노드 수 머리글.
std::string buildTreeText(const HierarchyResult& result, int maxDepth);

}  // namespace hv
