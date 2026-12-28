#include "HierarchyExtractor.h"
#include "HierarchyExtractorInternal.h"
#include "../scan/PathUtil.h"

namespace hv {

std::vector<std::string> relativeList(
    const std::vector<std::string>& absList, const std::string& root) {
  std::vector<std::string> out;
  for (const std::string& a : absList) {
    out.push_back(makeRelative(a, root));
  }
  return out;
}

std::vector<std::string> defineArgs(
    const std::map<std::string, std::string>& defs) {
  std::vector<std::string> out;
  for (const auto& kv : defs) {
    out.push_back(kv.second.empty() ? kv.first
                                    : kv.first + "=" + kv.second);
  }
  return out;
}

void fillFromSlang(const SlangOutput& s, HierarchyResult& r) {
  r.ok = s.ok;
  r.cancelled = s.cancelled;
  r.connectReady = s.connectReady;
  r.fatalError = s.fatalError;
  r.selectedTop = s.selectedTop;
  r.topCandidates = s.topCandidates;
  r.topCandidateInstances = s.topCandidateInstances;
  r.nodes = s.nodes;
  r.diagnostics = s.diagnostics;
  r.moduleDefs = s.moduleDefs;
  r.duplicateModules = s.duplicateModules;
  r.undefinedModules = s.undefinedModules;
  r.moduleInstanceCounts = s.moduleInstanceCounts;
  r.connect = s.connect;
  int maxDepth = 0;
  for (const HierarchyNode& n : r.nodes) {
    if (n.depth > maxDepth) { maxDepth = n.depth; }
  }
  r.maxDepth = maxDepth;
}

HierarchyResult extractHierarchy(const ScanConfig& cfg) {
  return extractHierarchy(cfg, ExtractCallbacks{});
}

}  // namespace hv
