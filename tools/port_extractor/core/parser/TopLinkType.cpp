#include "TopLinkInternal.h"

#ifdef VPE_HAS_SLANG
#include <cstddef>
#include <string>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/ast/symbols/ValueSymbol.h>

namespace vpe {
namespace topdetail {
using namespace slang;
using namespace slang::ast;

namespace {
std::string dirText(ArgumentDirection d) {
  if (d == ArgumentDirection::Out) { return "output"; }
  if (d == ArgumentDirection::InOut || d == ArgumentDirection::Ref) {
    return "inout";
  }
  return "input";
}

// InstanceBody의 포트 목록에서 이 내부 심볼을 쓰는 포트 방향을 찾는다.
std::string portDir(const InstanceBodySymbol& body, const Symbol& sym) {
  for (const Symbol* ps : body.getPortList()) {
    if (ps->kind != SymbolKind::Port) { continue; }
    const PortSymbol& p = ps->as<PortSymbol>();
    if (p.internalSymbol == &sym) { return dirText(p.direction); }
    if (p.internalSymbol == nullptr && p.name == sym.name) {
      return dirText(p.direction);
    }
  }
  return "";
}
}  // namespace

std::string topTypeForSymbol(const Symbol* sym) {
  if (sym == nullptr) { return ""; }
  const Scope* scope = sym->getParentScope();
  for (int i = 0; i < 32 && scope != nullptr; ++i) {
    const Symbol& owner = scope->asSymbol();
    if (owner.kind != SymbolKind::InstanceBody) {
      scope = owner.getParentScope();
      continue;
    }
    const std::string dir =
        portDir(owner.as<InstanceBodySymbol>(), *sym);
    if (!dir.empty()) { return dir; }
    break;
  }
  if (sym->kind == SymbolKind::Net) { return "wire"; }
  if (sym->kind == SymbolKind::Variable) { return "reg"; }
  return "";
}

std::string topTypeOf(const Expression& e) {
  const Expression& base = unwrapConn(e);
  const Symbol* sym = base.getSymbolReference();
  if (sym != nullptr) { return topTypeForSymbol(sym); }
  if (base.getConstant() != nullptr) { return "const"; }
  return "";
}
}  // namespace topdetail
}  // namespace vpe
#endif
