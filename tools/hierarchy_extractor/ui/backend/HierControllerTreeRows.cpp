#include "backend/HierAppController.h"
#include <unordered_map>
#include <unordered_set>

namespace {

std::string asciiLower(std::string s) {
  for (char& c : s) {
    if (c >= 'A' && c <= 'Z') { c = static_cast<char>(c + 32); }
  }
  return s;
}

bool nodeMatches(const hv::HierarchyNode& n, const std::string& q) {
  const std::string hay = n.instanceName + " " + n.moduleName + " " +
                          n.fullPath + " " + n.sourceFile;
  return asciiLower(hay).find(asciiLower(q)) != std::string::npos;
}

void markAncestors(const std::vector<hv::HierarchyNode>& nodes,
                   const std::unordered_map<std::string, size_t>& index,
                   const std::string& path, std::vector<bool>& keep) {
  std::string cur = path;
  while (!cur.empty()) {
    auto it = index.find(cur);
    if (it == index.end() || keep[it->second]) { return; }
    keep[it->second] = true;
    cur = nodes[it->second].parent;
  }
}

void markHits(const std::vector<hv::HierarchyNode>& nodes,
              const std::string& q,
              const std::unordered_map<std::string, size_t>& index,
              std::vector<bool>& keep, std::vector<bool>& hit, int& matches) {
  for (size_t i = 0; i < nodes.size(); ++i) {
    if (!nodeMatches(nodes[i], q)) { continue; }
    hit[i] = true;
    matches++;
    markAncestors(nodes, index, nodes[i].fullPath, keep);
  }
}

std::string rowLabel(const hv::HierarchyNode& n) {
  std::string s = n.instanceName + " (" + n.moduleName + ")";
  if (n.blackbox) { s += " (미정의/블랙박스)"; }
  return s;
}

}  // namespace

QVariantList HierAppController::treeRows(int& shown, int& matches) const {
  QVariantList rows;
  shown = 0;
  matches = 0;
  if (!result_.ok) { return rows; }
  const std::vector<hv::HierarchyNode>& nodes = result_.nodes;
  const size_t n = nodes.size();
  std::unordered_map<std::string, size_t> index;
  for (size_t i = 0; i < n; ++i) { index[nodes[i].fullPath] = i; }
  const std::string q = search_.toStdString();
  std::vector<bool> keep(n, false), hit(n, false);
  if (!q.empty()) { markHits(nodes, q, index, keep, hit, matches); }
  const bool searching = !q.empty();
  std::unordered_set<std::string> visible;
  for (size_t i = 0; i < n; ++i) {
    const hv::HierarchyNode& node = nodes[i];
    bool vis = false;
    if (searching) {
      vis = keep[i];
    } else {
      vis = node.parent.empty() || (visible.count(node.parent) > 0 &&
                                    expanded_.count(node.parent) > 0);
    }
    if (!vis) { continue; }
    visible.insert(node.fullPath);
    shown++;
    QVariantMap m;
    m.insert("path", QString::fromStdString(node.fullPath));
    m.insert("depth", node.depth);
    m.insert("label", QString::fromStdString(rowLabel(node)));
    m.insert("hasChildren", node.childCount > 0);
    m.insert("expanded", searching || expanded_.count(node.fullPath) > 0);
    m.insert("childCount", node.childCount);
    m.insert("match", static_cast<bool>(hit[i]));
    m.insert("blackbox", node.blackbox);
    rows.push_back(m);
  }
  return rows;
}
