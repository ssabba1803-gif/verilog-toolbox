#include "TopLinkAnalyzer.h"
#include <string>
#include <vector>
#include "TopLinkPrepare.h"
#include "TopLinkSlang.h"
#include "../reader/InputPreparer.h"

namespace vpe {
TopAnalysis analyzeTopLinks(const ExtractConfig& cfg,
                            const PreparedInputs& prep,
                            const std::vector<ModuleInfo>& modules,
                            const std::string& tempRoot) {
  TopAnalysis out;
  std::vector<std::string> targets;
  for (const ModuleInfo& m : modules) {
    ModuleTopLink link;
    link.moduleName = m.name;
    link.topFile = cfg.topFile;
    out.links.push_back(link);
    targets.push_back(m.name);
  }
  if (cfg.topFile.empty() || modules.empty()) { return out; }
  ExtractConfig topCfg;
  topCfg.inputFiles = {cfg.topFile};
  topCfg.allowSvExtension = true;
  topCfg.defines = cfg.defines;
  topCfg.extraIncludeDirs = topExtraDirs(cfg, prep);
  PreparedInputs topPrep = prepareInputs(topCfg, tempRoot);
  copyPrepWarnings(topPrep, out);
  if (!topPrep.ok || topPrep.utf8Files.empty()) {
    cleanupPrepared(topPrep);
    return out;
  }
  const TopSlangRequest req = buildTopRequest(cfg, prep, topPrep, targets);
  const TopSlangOutcome sl = collectTopLinks(req);
  cleanupPrepared(topPrep);
  mergeTopOutcome(sl, cfg, targets, out);
  return out;
}
}  // namespace vpe
