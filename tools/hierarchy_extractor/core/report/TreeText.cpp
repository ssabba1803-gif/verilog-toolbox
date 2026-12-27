#include "TreeText.h"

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

}  // namespace hv
