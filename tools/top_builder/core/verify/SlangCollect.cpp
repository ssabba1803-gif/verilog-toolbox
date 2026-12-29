#include "verify/SlangShared.h"

#ifdef TOP_VERIFY_HAS_SLANG
#include <string>
#include <vector>
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/SemanticFacts.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/ast/symbols/MemberSymbols.h>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/ast/types/Type.h>
#include <slang/text/SourceManager.h>

namespace top::verify::slangdetail {
namespace coldetail {

using namespace slang;
using namespace slang::ast;

QString directionText(ArgumentDirection d) {
  if (d == ArgumentDirection::In) { return QStringLiteral("input"); }
  if (d == ArgumentDirection::Out) { return QStringLiteral("output"); }
  return QStringLiteral("inout");
}

// 최상위 아래 직계 인스턴스와 연속 assign만 모은다(서브 내부는 안 내려감).
struct Collector : ASTVisitor<Collector, false, false> {
  const InstanceSymbol& root;
  RawTop& raw;
  std::vector<const InstanceSymbol*> children;

  Collector(const InstanceSymbol& r, RawTop& out) : root(r), raw(out) {}

  void handle(const InstanceSymbol& inst) {
    if (&inst == &root) { visitDefault(inst); return; }
    children.push_back(&inst);
  }

  void handle(const ContinuousAssignSymbol& ca) {
    collectAssign(ca, raw.maps);
  }
};

}  // namespace coldetail

void collectFromTop(const slang::ast::InstanceSymbol& root,
                    const slang::SourceManager& sm, RawTop& raw) {
  using namespace slang::ast;
  raw.rootPath = QString::fromStdString(root.getHierarchicalPath());
  for (const Symbol* ps : root.body.getPortList()) {
    if (ps->kind != SymbolKind::Port) { continue; }
    const PortSymbol& p = ps->as<PortSymbol>();
    TopPortDecl d;
    d.name = QString::fromStdString(std::string(p.name));
    d.dir = coldetail::directionText(p.direction);
    d.width = static_cast<int>(p.getType().getBitWidth());
    raw.topPorts.append(d);
  }
  coldetail::Collector col(root, raw);
  col.visit(root);
  for (const InstanceSymbol* inst : col.children) {
    ActualInstance ai;
    ai.name = QString::fromStdString(std::string(inst->name));
    ai.moduleName = QString::fromStdString(
        std::string(inst->getDefinition().name));
    ai.line = static_cast<int>(sm.getLineNumber(inst->location));
    for (const Symbol* ps : inst->body.getPortList()) {
      if (ps->kind != SymbolKind::Port) { continue; }
      const PortSymbol& port = ps->as<PortSymbol>();
      ActualPort ap;
      collectPort(port, inst->getPortConnection(port), sm, raw.rootPath,
                  raw.maps, ap);
      if (ap.line == 0) { ap.line = ai.line; }
      ai.ports.append(ap);
    }
    raw.instances.append(ai);
  }
}

}  // namespace top::verify::slangdetail
#endif
