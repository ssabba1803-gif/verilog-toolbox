#include "ConnectCollector.h"
#include "ConnectRefs.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/symbols/MemberSymbols.h>
#include <slang/ast/symbols/ValueSymbol.h>

namespace hv {
using namespace slang;
using namespace slang::ast;

bool ConnCollector::inModuleScope(const Symbol& sym) const {
  const Scope* p = sym.getParentScope();
  if (p == nullptr) { return false; }
  const SymbolKind k = p->asSymbol().kind;
  if (k == SymbolKind::InstanceBody) { return true; }
  if (k == SymbolKind::GenerateBlock) { return true; }
  return k == SymbolKind::GenerateBlockArray;
}

void ConnCollector::addNet(const ValueSymbol& sym, const std::string& kind) {
  if (!inModuleScope(sym)) { return; }
  // packed은 bitWidth, unpacked 배열은 $bits(getBitstreamWidth)로 전체 비트 수.
  const uint64_t bits = sym.getType().getBitstreamWidth();
  const int w = bits > (1u << 20) ? (1 << 20) : static_cast<int>(bits);
  addNetRecord(sym.getHierarchicalPath(), w, kind, sym.location);
}

void ConnCollector::addAssign(const ContinuousAssignSymbol& ca) {
  if (!inModuleScope(ca)) { return; }
  const Expression& a = ca.getAssignment();
  if (a.kind != ExpressionKind::Assignment) { return; }
  const AssignmentExpression& ae = a.as<AssignmentExpression>();
  std::vector<ConnRef> lhs;
  std::vector<ConnRef> rhs;
  collectConnRefs(ae.left(), lhs);
  collectConnRefs(ae.right(), rhs);
  if (lhs.size() != 1 || rhs.size() != 1) { return; }
  if (!lhs[0].slice.empty() || !rhs[0].slice.empty()) { return; }
  RawConnAlias al;
  al.fromKey = lhs[0].symPath;
  al.toKey = rhs[0].symPath;
  al.alias.kind = "assign";
  al.alias.file = relFile(ca.location);
  al.alias.line = static_cast<int>(sm.getLineNumber(ca.location));
  raw.aliases.push_back(al);
  addKey(al.fromKey);
  addKey(al.toKey);
}

}  // namespace hv
#endif
