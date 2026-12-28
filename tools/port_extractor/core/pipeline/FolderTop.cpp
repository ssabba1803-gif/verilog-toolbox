#include "FolderTop.h"
#include <algorithm>
#include <string>
#include "FolderTopInternal.h"

namespace vpe {
FolderTopPlan analyzeFolderTop(const std::vector<std::string>& inputs,
                               const std::vector<std::string>& includeDirs,
                               const ExtractConfig& baseCfg,
                               const std::string& tempBase,
                               const std::string& wantTop) {
  FolderTopPlan plan;
  const FolderTopRaw raw =
      scanFolderRoots(inputs, includeDirs, baseCfg, tempBase);
  plan.ok = raw.ok;
  plan.error = raw.error;
  plan.moduleFile = raw.moduleFile;
  if (!raw.ok) { return plan; }
  buildFolderModulePorts(raw, baseCfg, plan);
  for (const FolderTopRoot& r : raw.roots) {
    FolderTopCandidate c;
    c.moduleName = r.moduleName;
    c.sourceFile = r.file;
    c.childCount = static_cast<int>(r.children.size());
    plan.candidates.push_back(c);
  }
  std::sort(plan.candidates.begin(), plan.candidates.end(),
            [](const FolderTopCandidate& a, const FolderTopCandidate& b) {
              if (a.childCount != b.childCount) {
                return a.childCount > b.childCount;
              }
              return a.moduleName < b.moduleName;
            });
  std::string chosen = wantTop;
  if (chosen.empty() && !plan.candidates.empty() &&
      plan.candidates[0].childCount > 0) {
    chosen = plan.candidates[0].moduleName;
  }
  for (const FolderTopRoot& r : raw.roots) {
    if (r.moduleName != chosen) { continue; }
    plan.topModule = r.moduleName;
    plan.topFile = r.file;
    plan.instances = r.children;
    break;
  }
  return plan;
}
}  // namespace vpe
