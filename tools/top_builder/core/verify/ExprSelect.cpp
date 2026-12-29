#include "verify/SlangShared.h"

#ifdef TOP_VERIFY_HAS_SLANG
#include <slang/ast/Expression.h>
#include <slang/ast/expressions/MiscExpressions.h>
#include <slang/ast/expressions/SelectExpressions.h>

namespace top::verify::slangdetail {

using namespace slang;
using namespace slang::ast;

namespace selectdetail {

bool expandElement(const Expression& e, QVector<ConnBit>& out) {
  const auto& s = e.as<ElementSelectExpression>();
  int idx = 0;
  if (!constIntOf(s.selector(), idx)) { return false; }
  const Symbol* sym = s.value().getSymbolReference();
  if (sym == nullptr) { return false; }
  pushNetBit(out, QString::fromStdString(sym->getHierarchicalPath()), idx);
  return true;
}

bool expandRange(const Expression& e, QVector<ConnBit>& out) {
  const auto& s = e.as<RangeSelectExpression>();
  int l = 0;
  int r = 0;
  if (!constIntOf(s.left(), l) || !constIntOf(s.right(), r)) {
    return false;
  }
  const Symbol* sym = s.value().getSymbolReference();
  if (sym == nullptr) { return false; }
  const QString path = QString::fromStdString(sym->getHierarchicalPath());
  const int step = (l >= r) ? -1 : 1;
  for (int b = l;; b += step) {
    pushNetBit(out, path, b);
    if (b == r) { break; }
  }
  return true;
}

}  // namespace selectdetail

bool expandSelectExpr(const Expression& e, QVector<ConnBit>& out) {
  if (e.kind == ExpressionKind::ElementSelect) {
    return selectdetail::expandElement(e, out);
  }
  return selectdetail::expandRange(e, out);
}

}  // namespace top::verify::slangdetail
#endif
