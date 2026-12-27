#include "SlangRunOnce.h"
#include "AstTraverse.h"
#include "ConnectCollect.h"
#include "DiagConvert.h"
#include "ModuleDefs.h"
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

std::string joinErrors(std::span<const std::string> errors) {
  std::string out;
  for (const std::string& e : errors) {
    if (!out.empty()) { out += "; "; }
    out += e;
  }
  return out;
}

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
    res.fatalError = "no source files";
    return res;
  }
  slang::driver::Driver driver;
  driver.addStandardArgs();
  driver.languageVersion = slang::LanguageVersion::v1800_2017;
  driver.sourceLoader.addSeparateUnit(
      in.sourceFiles, in.includeDirs, in.defines, "");
  if (forceTop) { driver.options.topModules = {wantTop}; }
  if (!driver.parseAllSources()) {
    res.fatalError =
        "slang load error: " + joinErrors(driver.sourceLoader.getErrors());
    return res;
  }
  std::unique_ptr<slang::ast::Compilation> comp = driver.createCompilation();
  if (!comp) {
    res.fatalError = "slang compilation creation failed";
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
  } catch (const std::exception& e) {
    res.fatalError = std::string("slang exception: ") + e.what();
  }
  return res;
}

}  // namespace hv
#endif
