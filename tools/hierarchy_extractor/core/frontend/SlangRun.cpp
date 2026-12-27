#include "SlangRun.h"
#include "SlangRunOnce.h"

namespace hv {
namespace {

SlangOutput toOutput(RunOnceResult&& r) {
  SlangOutput out;
  out.fatalError = std::move(r.fatalError);
  out.selectedTop = std::move(r.selectedTop);
  out.topCandidates = std::move(r.candidates);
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

SlangOutput runSlang(const SlangInput& input) {
  SlangOutput out = toOutput(runSlangOnce(input, input.topModule, false));
  if (!out.fatalError.empty()) { return out; }
  if (!out.selectedTop.empty()) {
    out.ok = true;
    return out;
  }
  if (input.topModule.empty()) {
    out.ok = true;  // ambiguous: multiple top candidates, UI picks one
    return out;
  }
  if (!hasModule(out.moduleDefs, input.topModule)) {
    out.fatalError = "top module not found: " + input.topModule;
    return out;
  }
  RunOnceResult forced = runSlangOnce(input, input.topModule, true);
  if (!forced.fatalError.empty()) {
    out.fatalError = forced.fatalError;
    return out;
  }
  if (forced.selectedTop.empty()) {
    out.fatalError = "cannot elaborate top: " + input.topModule;
    return out;
  }
  out.selectedTop = forced.selectedTop;
  out.nodes = std::move(forced.nodes);
  out.undefinedModules = std::move(forced.undefinedModules);
  out.moduleInstanceCounts = std::move(forced.counts);
  out.connect = std::move(forced.connect);
  out.ok = true;
  return out;
}

}  // namespace hv
