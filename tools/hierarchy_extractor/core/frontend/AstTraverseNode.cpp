#include "AstTraverse.h"
#include <unordered_map>
#ifdef HIER_HAS_SLANG
namespace hv {

void finalizeChildren(std::vector<HierarchyNode>& nodes) {
  std::unordered_map<std::string, size_t> index;
  for (size_t i = 0; i < nodes.size(); i++) {
    index[nodes[i].fullPath] = i;
    nodes[i].childCount = 0;
  }
  for (const HierarchyNode& n : nodes) {
    if (n.parent.empty()) { continue; }
    const auto it = index.find(n.parent);
    if (it == index.end()) { continue; }
    nodes[it->second].childCount++;
  }
}

}  // namespace hv
#endif
