#include "HierarchyExtractorInternal.h"
#include "../scan/IncludeGraph.h"
#include "../scan/PathUtil.h"
#include <algorithm>

namespace hv {

std::string absFromRel(const std::string& root, const std::string& rel) {
  if (rel.empty()) { return ""; }
  const fs::path p = pathFromUtf8(rel);
  if (p.is_absolute()) { return pathToUtf8(p); }
  return normalizeAbs(pathFromUtf8(root) / p);
}

void fillUsageAndUnconnected(HierarchyResult& res,
                             const ScannedFiles& scanned) {
  std::set<std::string> usedMods;
  std::set<std::string> usedFilesRel;
  std::vector<std::string> usedFilesAbs;
  for (const HierarchyNode& n : res.nodes) {
    if (n.blackbox) { continue; }
    usedMods.insert(n.moduleName);
    const std::string abs = absFromRel(res.rootDir, n.sourceFile);
    if (abs.empty()) { continue; }
    usedFilesAbs.push_back(abs);
    usedFilesRel.insert(makeRelative(abs, res.rootDir));
  }
  std::sort(usedFilesAbs.begin(), usedFilesAbs.end());
  usedFilesAbs.erase(std::unique(usedFilesAbs.begin(), usedFilesAbs.end()),
                     usedFilesAbs.end());
  const std::vector<std::string> usedHdrAbs =
      collectUsedHeaders(usedFilesAbs, scanned.includeDirs);
  std::set<std::string> usedHdrRel;
  for (const std::string& h : usedHdrAbs) {
    usedHdrRel.insert(makeRelative(h, res.rootDir));
  }
  res.usedFiles.assign(usedFilesRel.begin(), usedFilesRel.end());
  res.usedHeaders.assign(usedHdrRel.begin(), usedHdrRel.end());
  std::set<std::string> unused;
  for (const ModuleDef& d : res.moduleDefs) {
    if (!usedMods.count(d.name)) { unused.insert(d.name); }
  }
  res.unusedModules.assign(unused.begin(), unused.end());
  const std::set<std::string> excluded(scanned.excludedFiles.begin(),
                                        scanned.excludedFiles.end());
  appendUnconnectedEntries(res, scanned, excluded, usedFilesRel,
                           usedHdrRel);
}

}  // namespace hv
