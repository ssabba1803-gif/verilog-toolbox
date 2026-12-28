#include "TopLinkInternal.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include "TopLinkConcat.h"
#include <slang/ast/symbols/BlockSymbols.h>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/ast/symbols/ValueSymbol.h>
#include <slang/ast/symbols/VariableSymbols.h>
#include <slang/ast/types/Type.h>
#include <slang/numeric/ConstantValue.h>

namespace vpe {
namespace topconcat {
namespace {
using namespace slang::ast;

void addType(const std::string& name, const Type& t,
             const std::string& type, DeclMap& out) {
  DeclInfo d;
  d.type = type;
  const int w = static_cast<int>(t.getBitWidth());
  if (w <= 0) {
    out[name] = d;
    return;
  }
  const slang::ConstantRange r = t.getFixedRange();
  const int hi = r.left >= r.right ? r.left : r.right;
  const int lo = r.left >= r.right ? r.right : r.left;
  d.width = hi - lo + 1;
  d.ok = d.width == w;
  d.range = hi == lo ? "[" + std::to_string(lo) + "]"
                     : "[" + std::to_string(hi) + ":" +
                       std::to_string(lo) + "]";
  out[name] = d;
}

void addNet(const Symbol& sym, DeclMap& out) {
  const NetSymbol& net = sym.as<NetSymbol>();
  if (net.isImplicit) { return; }
  addType(std::string(sym.name), net.getType(), "wire", out);
}

void collectSymbol(const Symbol& sym, DeclMap& out) {
  if (sym.kind == SymbolKind::Net) {
    addNet(sym, out);
    return;
  }
  if (sym.kind == SymbolKind::Variable) {
    addType(std::string(sym.name), sym.as<ValueSymbol>().getType(),
            "reg", out);
    return;
  }
  if (sym.kind != SymbolKind::Port) { return; }
  const PortSymbol& p = sym.as<PortSymbol>();
  if (p.internalSymbol != nullptr) {
    collectSymbol(*p.internalSymbol, out);
    return;
  }
  addType(std::string(p.name), p.getType(), "wire", out);
}
}  // namespace

DeclMap collectTopDecls(const slang::ast::InstanceBodySymbol& body) {
  DeclMap out;
  for (const Symbol& m : body.members()) { collectSymbol(m, out); }
  return out;
}
}  // namespace topconcat
}  // namespace vpe
#endif
