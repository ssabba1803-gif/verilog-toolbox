#include "HierarchyExtractor.h"
#include "HierarchyExtractorInternal.h"
#include "../frontend/SlangRun.h"
#include "../scan/FolderScanner.h"
#include "../scan/PathUtil.h"
#include <chrono>

namespace hv {
namespace {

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
  r.fatalError = s.fatalError;
  r.selectedTop = s.selectedTop;
  r.topCandidates = s.topCandidates;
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

}  // namespace

HierarchyResult extractHierarchy(const ScanConfig& cfg) {
  const auto t0 = std::chrono::steady_clock::now();
  HierarchyResult res;
  ScannedFiles scanned;
  std::string err;
  if (!scanInputs(cfg, scanned, err)) {
    res.fatalError = err;
    return res;
  }
  res.rootDir = scanned.rootDir;
  res.sourceFiles = relativeList(scanned.sources, res.rootDir);
  res.headerFiles = relativeList(scanned.headers, res.rootDir);
  res.includeDirs = relativeList(scanned.includeDirs, res.rootDir);
  SlangInput in;
  in.sourceFiles = scanned.sources;
  in.includeDirs = scanned.includeDirs;
  in.defines = defineArgs(scanned.defines);
  in.topModule = cfg.topModule;
  in.rootDir = res.rootDir;
  const SlangOutput slangOut = runSlang(in);
  fillFromSlang(slangOut, res);
  if (res.ok) { fillUsageAndUnconnected(res, scanned); }
  const auto t1 = std::chrono::steady_clock::now();
  res.elapsedMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
  return res;
}

}  // namespace hv
