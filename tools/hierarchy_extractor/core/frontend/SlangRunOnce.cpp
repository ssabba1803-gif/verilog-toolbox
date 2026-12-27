#include "SlangRunOnce.h"
#include "AstTraverse.h"
#include "ConnectCollect.h"
#include "DiagConvert.h"
#include "ModuleDefs.h"
#include "SlangPath.h"
#include <memory>
#include <span>
#ifdef HIER_HAS_SLANG
#include <slang/text/SourceManager.h>
#include <slang/ast/symbols/CompilationUnitSymbols.h>
#include <slang/driver/Driver.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/util/VersionInfo.h>

namespace hv {
namespace {

const slang::ast::InstanceSymbol* findTop(
    const slang::ast::RootSymbol& root, const std::string& name) {
  for (const slang::ast::InstanceSymbol* t : root.topInstances) {
    if (std::string(t->name) == name) { return t; }
  }
  return nullptr;
}

}  // namespace

RunOnceResult runSlangOnce(const SlangInput& in,
                           const std::string& wantTop, bool forceTop) {
  RunOnceResult res;
  if (in.sourceFiles.empty()) {
    res.fatalError = "읽을 소스 파일이 없습니다.";
    return res;
  }
  // Windows의 비ASCII 경로라면 slang이 읽을 ASCII 임시 무대를 거친다.
  slangstage::Stage stage = slangstage::stageForSlang(in);
  const SlangInput& src = stage.input;
  slang::driver::Driver driver;
  driver.addStandardArgs();
  driver.languageVersion = slang::LanguageVersion::v1800_2017;
  driver.sourceLoader.addSeparateUnit(
      src.sourceFiles, src.includeDirs, src.defines, "");
  if (forceTop) { driver.options.topModules = {wantTop}; }
  if (!driver.parseAllSources()) {
    res.fatalError = "Verilog 파일을 읽지 못했습니다. 경로와 문법을 확인하세요.";
    return res;
  }
  std::unique_ptr<slang::ast::Compilation> comp = driver.createCompilation();
  if (!comp) {
    res.fatalError = "Verilog 문법 분석을 시작하지 못했습니다.";
    return res;
  }
  try {
    const slang::ast::RootSymbol& root = comp->getRoot();
    const slang::SourceManager& sm = *comp->getSourceManager();
    convertDiagnostics(*comp, sm, in.rootDir, res.diagnostics);
    collectModuleDefs(*comp, sm, in.rootDir, res.moduleDefs,
                      res.duplicateModules);
    for (const slang::ast::InstanceSymbol* top : root.topInstances) {
      res.candidates.push_back(std::string(top->name));
    }
    const auto& tops = root.topInstances;
    const slang::ast::InstanceSymbol* chosen = nullptr;
    if (forceTop) { chosen = tops.empty() ? nullptr : tops[0]; }
    else if (!wantTop.empty()) { chosen = findTop(root, wantTop); }
    else if (res.candidates.size() == 1) { chosen = tops[0]; }
    if (chosen != nullptr) {
      res.selectedTop = std::string(chosen->name);
      TraverseOutput trav;
      traverseTop(*chosen, sm, in.rootDir, trav);
      res.nodes = std::move(trav.nodes);
      res.undefinedModules = std::move(trav.undefinedModules);
      res.counts = std::move(trav.moduleInstanceCounts);
      collectConnections(*chosen, sm, in.rootDir, res.connect);
    }
  } catch (const std::exception&) {
    res.fatalError = "Verilog 문법 분석 중 예상치 못한 오류가 발생했습니다.";
  }
  return res;
}

}  // namespace hv
#endif
