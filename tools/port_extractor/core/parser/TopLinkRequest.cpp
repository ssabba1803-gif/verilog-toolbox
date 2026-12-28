#include "TopLinkPrepare.h"
#include <string>
#include <vector>
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace {
void addUniqueReq(std::vector<std::string>& v, const std::string& s) {
  if (s.empty()) { return; }
  const std::string key = pathKey(s);
  for (const std::string& x : v) {
    if (pathKey(x) == key) { return; }
  }
  v.push_back(s);
}

// Top 파일이 서브 모듈 파일을 직접 `include했는지 확인한다.
bool topIncludesInput(const PreparedInputs& topPrep,
                      const std::string& input) {
  if (input.empty()) { return false; }
  const std::string key = pathKey(input);
  for (const auto& kv : topPrep.headerTexts) {
    if (pathKey(kv.first) == key) { return true; }
  }
  return false;
}
}  // namespace

TopSlangRequest buildTopRequest(const ExtractConfig& cfg,
                                const PreparedInputs& prep,
                                const PreparedInputs& topPrep,
                                const std::vector<std::string>& targets) {
  TopSlangRequest req;
  req.targets = targets;
  req.topText = topPrep.sources.empty() ? "" : topPrep.sources[0].text;
  for (const std::string& f : topPrep.utf8Files) {
    addUniqueReq(req.opts.utf8Files, f);
  }
  const std::string input = cfg.inputFiles.empty() ? "" : cfg.inputFiles[0];
  const bool same = !input.empty() && pathKey(input) == pathKey(cfg.topFile);
  if (!same && !topIncludesInput(topPrep, input)) {
    for (const std::string& f : prep.utf8Files) {
      addUniqueReq(req.opts.utf8Files, f);
    }
  }
  for (const std::string& d : topPrep.includeDirs) {
    addUniqueReq(req.opts.includeDirs, d);
  }
  for (const std::string& d : prep.includeDirs) {
    addUniqueReq(req.opts.includeDirs, d);
  }
  req.opts.defines = cfg.defines;
  for (const auto& kv : prep.utf8ToOriginal) {
    req.fileToOrig[kv.first] = kv.second;
  }
  for (const auto& kv : topPrep.utf8ToOriginal) {
    req.fileToOrig[kv.first] = kv.second;
  }
  req.topOrigFiles.push_back(cfg.topFile);
  for (const auto& kv : topPrep.headerTexts) {
    req.topOrigFiles.push_back(kv.first);
  }
  return req;
}
}  // namespace vpe
