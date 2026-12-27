#pragma once
#include <set>
#include "../scan/FolderScanner.h"
#include "../types/ResultTypes.h"

namespace hv {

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
