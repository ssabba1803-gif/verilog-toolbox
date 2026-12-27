#include "HierarchyExtractorInternal.h"
#include "../scan/PathUtil.h"
#include <algorithm>

namespace hv {
namespace {

void appendSourceEntries(HierarchyResult& res, const ScannedFiles& scanned,
                         const std::set<std::string>& excluded,
                         const std::set<std::string>& usedFilesRel) {
  std::vector<std::string> srcAll = scanned.sources;
  srcAll.insert(srcAll.end(), scanned.excludedFiles.begin(),
                scanned.excludedFiles.end());
  std::sort(srcAll.begin(), srcAll.end());
  srcAll.erase(std::unique(srcAll.begin(), srcAll.end()), srcAll.end());
  for (const std::string& abs : srcAll) {
    if (!isSourceExt(abs)) { continue; }
    const std::string rel = makeRelative(abs, res.rootDir);
    if (usedFilesRel.count(rel)) { continue; }
    res.unconnected.push_back(makeEntry(
        abs, rel, modulesInFile(res.moduleDefs, rel),
        sourceReason(rel, excluded, res)));
  }
}

void appendHeaderEntries(HierarchyResult& res, const ScannedFiles& scanned,
                         const std::set<std::string>& excluded,
                         const std::set<std::string>& usedHdrRel) {
  std::vector<std::string> hdrAll = scanned.headers;
  hdrAll.insert(hdrAll.end(), scanned.excludedFiles.begin(),
                scanned.excludedFiles.end());
  std::sort(hdrAll.begin(), hdrAll.end());
  hdrAll.erase(std::unique(hdrAll.begin(), hdrAll.end()), hdrAll.end());
  for (const std::string& abs : hdrAll) {
    if (!isHeaderExt(abs)) { continue; }
    const std::string rel = makeRelative(abs, res.rootDir);
    if (usedHdrRel.count(rel)) { continue; }
    const std::string reason = excluded.count(abs) ? "제외됨" : "미사용";
    res.unconnected.push_back(makeEntry(abs, rel, "-", reason));
  }
}

}  // namespace

void appendUnconnectedEntries(HierarchyResult& res,
                              const ScannedFiles& scanned,
                              const std::set<std::string>& excluded,
                              const std::set<std::string>& usedFilesRel,
                              const std::set<std::string>& usedHdrRel) {
  appendSourceEntries(res, scanned, excluded, usedFilesRel);
  appendHeaderEntries(res, scanned, excluded, usedHdrRel);
  std::sort(res.unconnected.begin(), res.unconnected.end(),
            [](const UnconnectedFile& a, const UnconnectedFile& b) {
              return a.path < b.path;
            });
}

}  // namespace hv
