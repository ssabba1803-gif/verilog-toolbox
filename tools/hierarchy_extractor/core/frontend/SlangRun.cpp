#include "SlangRun.h"
#include "SlangRunOnce.h"

namespace hv {
namespace {

SlangOutput toOutput(RunOnceResult&& r) {
  SlangOutput out;
  out.cancelled = r.cancelled;
  out.connectReady = r.connectReady;
  out.fatalError = std::move(r.fatalError);
  out.selectedTop = std::move(r.selectedTop);
  out.topCandidates = std::move(r.candidates);
  out.topCandidateInstances = std::move(r.candidateCounts);
  out.nodes = std::move(r.nodes);
  out.diagnostics = std::move(r.diagnostics);
  out.moduleDefs = std::move(r.moduleDefs);
  out.duplicateModules = std::move(r.duplicateModules);
  out.undefinedModules = std::move(r.undefinedModules);
  out.moduleInstanceCounts = std::move(r.counts);
  out.connect = std::move(r.connect);
  return out;
}

bool hasModule(const std::vector<ModuleDef>& defs,
               const std::string& name) {
  for (const ModuleDef& d : defs) {
    if (d.name == name) { return true; }
  }
  return false;
}

}  // namespace

SlangOutput runSlang(const SlangInput& input, const ExtractCallbacks* cb) {
  SlangOutput out =
      toOutput(runSlangOnce(input, input.topModule, false, cb));
  if (out.cancelled || !out.fatalError.empty()) { return out; }
  if (!out.selectedTop.empty()) {
    out.ok = true;
    return out;
  }
  if (input.topModule.empty()) {
    out.ok = true;  // ambiguous: multiple top candidates, UI picks one
    return out;
  }
  if (!hasModule(out.moduleDefs, input.topModule)) {
    out.fatalError = "최상위 모듈 '" + input.topModule + "'을(를) 찾지 못했습니다.";
    return out;
  }
  RunOnceResult forced = runSlangOnce(input, input.topModule, true, cb);
  if (forced.cancelled) {
    out.cancelled = true;
    return out;
  }
  if (!forced.fatalError.empty()) {
    out.fatalError = forced.fatalError;
    return out;
  }
  if (forced.selectedTop.empty()) {
    out.fatalError = "최상위 모듈 '" + input.topModule + "'을(를) 펼치지 못했습니다.";
    return out;
  }
  out.selectedTop = forced.selectedTop;
  out.nodes = std::move(forced.nodes);
  out.undefinedModules = std::move(forced.undefinedModules);
  out.moduleInstanceCounts = std::move(forced.counts);
  out.connect = std::move(forced.connect);
  out.connectReady = forced.connectReady;
  out.ok = true;
  return out;
}

}  // namespace hv
