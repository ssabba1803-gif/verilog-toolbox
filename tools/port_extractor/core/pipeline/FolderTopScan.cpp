#include "FolderTopInternal.h"
#include <exception>
#include <string>
#include <utility>
#include <vector>
#ifdef VPE_HAS_SLANG
#include <slang/ast/symbols/CompilationUnitSymbols.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/driver/Driver.h>
#include "FolderTopSlangUtil.h"
#endif

namespace vpe {
FolderTopRaw scanFolderRoots(const std::vector<std::string>& inputs,
                             const std::vector<std::string>& includeDirs,
                             const ExtractConfig& baseCfg,
                             const std::string& tempBase) {
  FolderTopRaw out;
#ifndef VPE_HAS_SLANG
  out.error = "문법 분석 엔진이 없어 Top 자동 감지를 건너뜁니다.";
  return out;
#else
  using namespace slang;
  using namespace slang::ast;
  ftop::PrepSet set;
  for (const std::string& f : inputs) { set.add(f, baseCfg, tempBase); }
  for (const std::string& d : includeDirs) { set.dirs.push_back(d); }
  driver::Driver driver;
  driver.addStandardArgs();
  driver.languageVersion = LanguageVersion::v1800_2017;
  for (const std::string& f : set.utf8) {
    driver.sourceLoader.addFiles(f);
  }
  for (const std::string& d : set.dirs) {
    driver.sourceManager.addUserDirectories(d);
  }
  for (const auto& kv : baseCfg.defines) {
    driver.options.defines.push_back(
        kv.second.empty() ? kv.first : kv.first + "=" + kv.second);
  }
  try {
    if (!driver.parseAllSources()) {
      out.error = "폴더의 Verilog 파일을 읽지 못했습니다.";
      return out;
    }
    auto comp = driver.createCompilation();
    if (comp == nullptr) {
      out.error = "폴더 Verilog 문법 분석을 시작하지 못했습니다.";
      return out;
    }
    const SourceManager& sm = *comp->getSourceManager();
    for (const Symbol* s : comp->getDefinitions()) {
      if (s->kind != SymbolKind::Definition) { continue; }
      out.moduleFile[std::string(s->name)] =
          ftop::origOfSlang(set, sm, s->location);
    }
    for (const InstanceSymbol* root : comp->getRoot().topInstances) {
      FolderTopRoot r;
      r.moduleName = std::string(root->getDefinition().name);
      r.file = ftop::origOfSlang(set, sm, root->getDefinition().location);
      r.line = static_cast<int>(sm.getLineNumber(root->location));
      ftop::ChildScan scan(*root);
      scan.visit(*root);
      for (const InstanceSymbol* c : scan.children) {
        FolderTopInstance inst;
        inst.moduleName = std::string(c->getDefinition().name);
        inst.instancePath =
            ftop::relPath(std::string(c->getHierarchicalPath()),
                          scan.rootPath);
        inst.sourceFile =
            ftop::origOfSlang(set, sm, c->getDefinition().location);
        inst.line = static_cast<int>(sm.getLineNumber(c->location));
        r.children.push_back(std::move(inst));
      }
      out.roots.push_back(std::move(r));
    }
    try {
      collectFolderModules(*comp, sm, set, out.modules);
    } catch (const std::exception&) {
      out.modules.clear();
    }
    out.ok = true;
  } catch (const std::exception&) {
    out.error = "폴더 Verilog 분석 중 예상치 못한 오류가 발생했습니다.";
  }
  return out;
#endif
}
}  // namespace vpe
