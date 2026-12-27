#include "DepthFilter.h"

namespace hv {

std::vector<HierarchyNode> nodesWithinDepth(const HierarchyResult& result,
                                            int maxDepth) {
  if (maxDepth < 0) { return result.nodes; }
  std::vector<HierarchyNode> out;
  for (const HierarchyNode& n : result.nodes) {
    if (n.depth <= maxDepth) { out.push_back(n); }
  }
  return out;
}

int countWithinDepth(const HierarchyResult& result, int maxDepth) {
  if (maxDepth < 0) { return static_cast<int>(result.nodes.size()); }
  int count = 0;
  for (const HierarchyNode& n : result.nodes) {
    if (n.depth <= maxDepth) { count++; }
  }
  return count;
}

}  // namespace hv
