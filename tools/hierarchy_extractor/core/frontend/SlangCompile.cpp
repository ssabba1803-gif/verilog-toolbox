#include "SlangCompile.h"
#include "AstTraverse.h"
#include "ConnectCollect.h"
#include "DiagConvert.h"
#include "ModuleDefs.h"
#include "SlangPhase.h"
#include "TopCandidates.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/CompilationUnitSymbols.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/text/SourceManager.h>

namespace hv {
namespace {

const slang::ast::InstanceSymbol* findTop(
    const slang::ast::RootSymbol& root, const std::string& name) {
  for (const slang::ast::InstanceSymbol* t : root.topInstances) {
    if (std::string(t->name) == name) { return t; }
  }
  return nullptr;
}

void collectChosen(const slang::ast::InstanceSymbol& chosen,
                   const slang::SourceManager& sm, const std::string& rootDir,
                   bool wantConnect, RunOnceResult& res,
                   const ExtractCallbacks* cb) {
  res.selectedTop = std::string(chosen.name);
  slangPhase(cb, ProgressStage::Index, "인스턴스 계층 수집 중");
  TraverseOutput trav;
  trav.cb = cb;
  traverseTop(chosen, sm, rootDir, trav);
  if (trav.cancelled || slangCancelled(cb)) {
    res.cancelled = true;
    return;
  }
  res.nodes = std::move(trav.nodes);
  res.undefinedModules = std::move(trav.undefinedModules);
  res.counts = std::move(trav.moduleInstanceCounts);
  if (!wantConnect) { return; }
  slangPhase(cb, ProgressStage::Index, "포트 연결·넷 수집 중", 0,
             static_cast<int>(res.nodes.size()));
  const CancelCallback* cancelPtr =
      cb != nullptr ? &cb->isCancelled : nullptr;
  collectConnections(chosen, sm, rootDir, res.connect, cancelPtr,
                     &res.cancelled);
  if (!res.cancelled) { res.connectReady = true; }
}

}  // namespace

void collectCompilation(slang::ast::Compilation& comp,
                        const SlangInput& in, const std::string& wantTop,
                        bool forceTop, RunOnceResult& res,
                        const ExtractCallbacks* cb) {
  try {
    const slang::ast::RootSymbol& root = comp.getRoot();
    if (slangCancelled(cb)) {
      res.cancelled = true;
      return;
    }
    const slang::SourceManager& sm = *comp.getSourceManager();
    convertDiagnostics(comp, sm, in.rootDir, res.diagnostics);
    slangPhase(cb, ProgressStage::Index, "모듈 정의 수집 중");
    collectModuleDefs(comp, sm, in.rootDir, res.moduleDefs,
                      res.duplicateModules);
    slangPhase(cb, ProgressStage::Index, "모듈 정의 수집 중",
               static_cast<int>(res.moduleDefs.size()), 0);
    collectTopCandidates(root, res.candidates, res.candidateCounts);
    const auto& tops = root.topInstances;
    const slang::ast::InstanceSymbol* chosen = nullptr;
    if (forceTop) { chosen = tops.empty() ? nullptr : tops[0]; }
    else if (!wantTop.empty()) { chosen = findTop(root, wantTop); }
    else if (res.candidates.size() == 1) { chosen = tops[0]; }
    if (chosen != nullptr) {
      collectChosen(*chosen, sm, in.rootDir, in.collectConnections, res,
                    cb);
    }
  } catch (const std::exception&) {
    res.fatalError = "Verilog 문법 분석 중 예상치 못한 오류가 발생했습니다.";
  }
}

}  // namespace hv
#endif
