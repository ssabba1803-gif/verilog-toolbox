#include "TopLinkAnalyzer.h"
#include <string>
#include <utility>
#include <vector>
#include "MacroScan.h"
#include "TopLinkFpga.h"
#include "TopLinkPrepare.h"
#include "TopLinkSlang.h"
#include "../file_guard/PathUtil.h"
#include "../reader/InputPreparer.h"

namespace vpe {
namespace {
bool isTopHeader(const PreparedInputs& topPrep, const std::string& f) {
  const std::string key = pathKey(f);
  for (const auto& kv : topPrep.headerTexts) {
    if (pathKey(kv.first) == key) { return true; }
  }
  return false;
}

// 폴더 Top 매칭의 다른 서브모듈 파일을 함께 UTF-8로 준비한다.
std::vector<PreparedInputs> prepareSupport(const ExtractConfig& cfg,
                                           const PreparedInputs& prep,
                                           const PreparedInputs& topPrep,
                                           const std::string& tempRoot) {
  std::vector<PreparedInputs> out;
  const std::string topKey = pathKey(cfg.topFile);
  for (const std::string& f : cfg.topSupportFiles) {
    if (f.empty() || pathKey(f) == topKey || isTopHeader(topPrep, f)) {
      continue;
    }
    ExtractConfig sc;
    sc.inputFiles = {f};
    sc.allowSvExtension = true;
    sc.defines = cfg.defines;
    sc.extraIncludeDirs = topExtraDirs(cfg, prep);
    PreparedInputs sp = prepareInputs(sc, tempRoot);
    if (!sp.ok || sp.utf8Files.empty()) {
      cleanupPrepared(sp);
      continue;
    }
    out.push_back(std::move(sp));
  }
  return out;
}
}  // namespace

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
  for (const SourceText& st : topPrep.sources) {
    addMacroDirectiveWarnings(st.path, st.text, out.diagnostics);
  }
  if (!topPrep.ok || topPrep.utf8Files.empty()) {
    cleanupPrepared(topPrep);
    return out;
  }
  std::vector<PreparedInputs> supports =
      prepareSupport(cfg, prep, topPrep, tempRoot);
  for (const PreparedInputs& sp : supports) {
    topPrep.utf8Files.push_back(sp.utf8Files[0]);
    for (const auto& kv : sp.utf8ToOriginal) {
      topPrep.utf8ToOriginal[kv.first] = kv.second;
    }
  }
  const TopSlangRequest req = buildTopRequest(cfg, prep, topPrep, targets);
  TopSlangOutcome sl = collectTopLinks(req);
  runFpgaCompare(sl, req);
  for (PreparedInputs& sp : supports) { cleanupPrepared(sp); }
  cleanupPrepared(topPrep);
  mergeTopOutcome(sl, cfg, targets, out);
  return out;
}
}  // namespace vpe
