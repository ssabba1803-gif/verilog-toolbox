#include "FolderTopSlangUtil.h"
#ifdef VPE_HAS_SLANG
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "../parser/SlangCollectInternal.h"

namespace vpe {
namespace ftop {
using namespace slang;
namespace {
// 이미 만든 컴파일 트리를 한 번 더 훑어 모듈별 RawPort를 모은다.
struct ModuleVisitor : ast::ASTVisitor<ModuleVisitor, false, false> {
  const SourceManager& sm;
  const PrepSet& set;
  std::map<std::string, RawModule>& byName;
  std::set<std::string> visited;
  bool asChild = false;

  ModuleVisitor(const SourceManager& sm_, const PrepSet& set_,
                std::map<std::string, RawModule>& byName_)
      : sm(sm_), set(set_), byName(byName_) {}

  void handle(const ast::InstanceSymbol& inst) {
    const std::string name(inst.getDefinition().name);
    auto it = byName.find(name);
    if (it == byName.end()) {
      RawModule m;
      m.name = name;
      const auto& defLoc = inst.getDefinition().location;
      m.sourceFile = origOfSlang(set, sm, defLoc);
      m.sourceLine = static_cast<int>(sm.getLineNumber(defLoc));
      slangdetail::collectOne(inst, sm, m);
      it = byName.emplace(name, std::move(m)).first;
    }
    if (asChild) { it->second.instantiatedByOther = true; }
    if (!visited.insert(name).second) { return; }
    const bool prev = asChild;
    asChild = true;
    visitDefault(inst);
    asChild = prev;
  }
};
}  // namespace

void collectFolderModules(ast::Compilation& comp, const SourceManager& sm,
                          const PrepSet& set, std::vector<RawModule>& out) {
  std::map<std::string, RawModule> byName;
  ModuleVisitor v(sm, set, byName);
  for (const ast::InstanceSymbol* top : comp.getRoot().topInstances) {
    v.asChild = false;
    v.visit(*top);
  }
  for (auto& kv : byName) { out.push_back(std::move(kv.second)); }
}
}  // namespace ftop
}  // namespace vpe
#endif
