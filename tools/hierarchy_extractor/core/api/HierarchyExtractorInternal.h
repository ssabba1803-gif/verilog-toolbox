#pragma once
#include <set>
#include "../frontend/SlangRun.h"
#include "../scan/FolderScanner.h"
#include "../types/ResultTypes.h"

namespace hv {

std::vector<std::string> relativeList(
    const std::vector<std::string>& absList, const std::string& root);
std::vector<std::string> defineArgs(
    const std::map<std::string, std::string>& defs);
void fillFromSlang(const SlangOutput& s, HierarchyResult& r);
std::string absFromRel(const std::string& root, const std::string& rel);
void fillUsageAndUnconnected(HierarchyResult& result,
                             const ScannedFiles& scanned);
std::string modulesInFile(const std::vector<ModuleDef>& defs,
                          const std::string& rel);
std::string sourceReason(const std::string& rel,
                         const std::set<std::string>& excluded,
                         const HierarchyResult& res);
UnconnectedFile makeEntry(const std::string& abs, const std::string& rel,
                          const std::string& modules,
                          const std::string& reason);
void appendUnconnectedEntries(HierarchyResult& res,
                              const ScannedFiles& scanned,
                              const std::set<std::string>& excluded,
                              const std::set<std::string>& usedFilesRel,
                              const std::set<std::string>& usedHdrRel);

}  // namespace hv
