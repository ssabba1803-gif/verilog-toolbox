#include "TopLinkSlangInternal.h"

#ifdef VPE_HAS_SLANG
#include <set>
#include <string>
#include <utility>
#include <vector>
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/symbols/BlockSymbols.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include "TopLinkConnect.h"
#include "TopLinkInternal.h"
#include "TopLinkLogic.h"
#include "TopLinkLogicInternal.h"

namespace vpe {
namespace topslang {
using namespace slang;
namespace {
// 최상위 인스턴스 아래 직계 자식만 찾는다(생성 블록 내부 포함).
struct ChildCollector : ast::ASTVisitor<ChildCollector, false, false> {
  const ast::InstanceSymbol& root;
  std::string rootPath;
  std::set<std::string> targets;
  std::vector<const ast::InstanceSymbol*> found;  // targets 해당
  std::vector<const ast::InstanceSymbol*> all;    // 모든 직계 자식

  ChildCollector(const ast::InstanceSymbol& r,
                 const std::vector<std::string>& t)
      : root(r), rootPath(r.getHierarchicalPath()) {
    for (const std::string& n : t) { targets.insert(n); }
  }
  void handle(const ast::InstanceSymbol& inst) {
    if (&inst == &root) { visitDefault(inst); return; }
    // 서브 모듈 내부(중첩 계층)는 Top Builder 최상위 연결이 아니다.
    all.push_back(&inst);
    const bool hit =
        targets.count(std::string(inst.getDefinition().name)) != 0;
    if (hit) { found.push_back(&inst); }
  }
  void handle(const ast::GenerateBlockSymbol& b) { visitDefault(b); }
  void handle(const ast::GenerateBlockArraySymbol& a) { visitDefault(a); }
  void handle(const ast::InstanceArraySymbol& a) { visitDefault(a); }
};
}  // namespace

void collectLinks(
    ast::Compilation& comp, const SourceManager& sm,
    const TopSlangRequest& req,
    std::map<std::string, std::vector<TopInstanceLink>>& byMod,
    TopSlangOutcome& out) {
  for (const ast::InstanceSymbol* root : comp.getRoot().topInstances) {
    const std::string rf =
        mapFile(req, std::string(sm.getFileName(root->location)));
    if (!isTopOrig(req, rf)) { continue; }
    ChildCollector col(*root, req.targets);
    col.visit(*root);
    std::vector<topdetail::InstanceNets> nets;
    for (const ast::InstanceSymbol* inst : col.all) {
      topdetail::InstanceNets n;
      topdetail::collectInstanceNets(*inst, col.rootPath, sm, n);
      nets.push_back(std::move(n));
    }
    const topconcat::DeclMap decls = topconcat::collectTopDecls(root->body);
    const toplogic::Db db = toplogic::collectLogic(*root, sm, req);
    for (const ast::InstanceSymbol* inst : col.found) {
      const std::string mod(inst->getDefinition().name);
      TopInstanceLink link =
          topdetail::collectInstance(*inst, col.rootPath, sm);
      applyConcatPorts(link, *inst, decls, req, out);
      topdetail::fillConnectedTo(nets, link, &db);
      byMod[mod].push_back(std::move(link));
    }
    toplogic::addLogicWarnings(db, nets, out);
  }
}
}  // namespace topslang
}  // namespace vpe
#endif
