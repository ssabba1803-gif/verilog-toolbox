#include "TreeText.h"
#include "DepthFilter.h"

namespace hv {

std::string treeLine(const HierarchyNode& node) {
  std::string line(static_cast<size_t>(node.depth) * 2, ' ');
  line += node.instanceName;
  line += " (";
  line += node.moduleName;
  line += ")";
  if (node.blackbox) { line += " (미정의/블랙박스)"; }
  return line;
}

std::string buildTreeText(const HierarchyResult& result) {
  std::string out;
  for (const HierarchyNode& n : result.nodes) {
    out += treeLine(n);
    out += "\n";
  }
  return out;
}

std::string buildTreeText(const HierarchyResult& result, int maxDepth) {
  if (maxDepth < 0) { return buildTreeText(result); }
  const std::vector<HierarchyNode> nodes =
      nodesWithinDepth(result, maxDepth);
  std::string out = "# 표시 깊이 ≤ " + std::to_string(maxDepth) +
      " (표시 " + std::to_string(nodes.size()) + " / 전체 " +
      std::to_string(result.nodes.size()) + " 노드)\n";
  for (const HierarchyNode& n : nodes) {
    out += treeLine(n);
    out += "\n";
  }
  return out;
}

}  // namespace hv
