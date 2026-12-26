#include "PortDiff.h"
#include <string>
#include "DiffEngine.h"
#include "PortsTable.h"
#include "../pipeline/ExtractPipeline.h"
#include "../parser/SlangFrontend.h"

namespace vpe {
namespace {

std::string firstErrorText(const ExtractResult& res) {
  for (const Diagnostic& d : res.diagnostics) {
    if (d.severity != Severity::Error) { continue; }
    if (!d.fixHint.empty()) { return d.message + " (" + d.fixHint + ")"; }
    return d.message;
  }
  return "분석 오류";
}

bool loadTopModule(const std::string& path, const std::string& tempBase,
                   ModuleInfo& out, std::string& error) {
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  SlangFrontend frontend;
  ExtractResult res = analyzeInputs(cfg, frontend, tempBase);
  if (res.status == "error" || res.modules.empty()) {
    error = firstErrorText(res);
    return false;
  }
  out = res.modules.front();
  return true;
}

void countChange(const ChangeEntry& e, PortDiffSummary& s) {
  if (e.kind == ChangeKind::Added) { ++s.added; return; }
  if (e.kind == ChangeKind::Removed) { ++s.removed; return; }
  if (e.kind == ChangeKind::WidthChanged) { ++s.widthChanged; return; }
  ++s.directionChanged;
}

}  // namespace

PortDiffResult diffModulePorts(const ModuleInfo& oldMod,
                               const ModuleInfo& newMod) {
  PortDiffResult out;
  std::vector<PreviousPort> prev;
  for (const PortInfo& p : oldMod.ports) {
    PreviousPort q;
    q.moduleName = "";  // 모듈명이 바뀌어도 포트 이름으로 비교한다.
    q.sheetName = "Ports";
    q.direction = p.direction;
    q.bitDepth = bitDepthText(p);
    q.name = p.name;
    prev.push_back(q);
  }
  const DiffOutput diff = diffAgainstPrevious(prev, {newMod});
  out.changes = diff.changes;
  out.oldModule = oldMod.name;
  out.newModule = newMod.name;
  out.oldPortCount = static_cast<int>(oldMod.ports.size());
  out.newPortCount = static_cast<int>(newMod.ports.size());
  for (ChangeEntry& e : out.changes) {
    if (e.moduleName.empty()) { e.moduleName = oldMod.name; }
    countChange(e, out.summary);
  }
  out.ok = true;
  return out;
}

PortDiffResult diffPortFiles(const std::string& oldPath,
                             const std::string& newPath,
                             const std::string& tempBase) {
  PortDiffResult out;
  ModuleInfo oldMod;
  std::string err;
  if (!loadTopModule(oldPath, tempBase, oldMod, err)) {
    out.error = "이전 파일을 분석하지 못했습니다: " + err;
    return out;
  }
  ModuleInfo newMod;
  if (!loadTopModule(newPath, tempBase, newMod, err)) {
    out.error = "새 파일을 분석하지 못했습니다: " + err;
    return out;
  }
  return diffModulePorts(oldMod, newMod);
}

}  // namespace vpe
