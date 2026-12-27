#include "HierarchyExtractorInternal.h"
#include "../scan/PathUtil.h"
#include <algorithm>

namespace hv {
namespace {

bool hasErrorInFile(const std::vector<DiagnosticItem>& diags,
                    const std::string& rel) {
  for (const DiagnosticItem& d : diags) {
    if (d.severity == "ERROR" && d.file == rel) { return true; }
  }
  return false;
}

bool hasDupDefInFile(const std::vector<ModuleDef>& defs,
                     const std::string& rel) {
  for (const ModuleDef& d : defs) {
    if (d.duplicate && d.file == rel) { return true; }
  }
  return false;
}

}  // namespace

std::string modulesInFile(const std::vector<ModuleDef>& defs,
                          const std::string& rel) {
  std::vector<std::string> names;
  for (const ModuleDef& d : defs) {
    if (d.file == rel) { names.push_back(d.name); }
  }
  std::sort(names.begin(), names.end());
  names.erase(std::unique(names.begin(), names.end()), names.end());
  return names.empty() ? "-" : joinCsv(names);
}

std::string sourceReason(const std::string& rel,
                         const std::set<std::string>& excluded,
                         const HierarchyResult& res) {
  if (excluded.count(absFromRel(res.rootDir, rel))) { return "제외됨"; }
  if (hasErrorInFile(res.diagnostics, rel)) { return "파싱 오류"; }
  if (hasDupDefInFile(res.moduleDefs, rel)) { return "중복"; }
  return "미사용";
}

UnconnectedFile makeEntry(const std::string& abs, const std::string& rel,
                          const std::string& modules,
                          const std::string& reason) {
  UnconnectedFile f;
  f.path = rel;
  f.modules = modules;
  f.reason = reason;
  f.sizeBytes = fileSizeBytes(abs);
  f.mtime = fileMtimeText(abs);
  return f;
}
}  // namespace hv
