#include "verify/SlangShared.h"
#ifdef TOP_VERIFY_HAS_SLANG
#include <slang/ast/Expression.h>
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/expressions/ConversionExpression.h>
#include <slang/ast/expressions/MiscExpressions.h>
#include <slang/ast/expressions/OperatorExpressions.h>
#include <slang/ast/types/Type.h>

namespace top::verify::slangdetail {

using namespace slang;
using namespace slang::ast;

namespace exprdetail {

bool expandAssign(const Expression& e, QVector<ConnBit>& out) {
  const auto& a = e.as<AssignmentExpression>();
  if (!a.isLValueArg()) { return false; }
  return expandExprBits(a.left(), out);
}

bool expandConv(const Expression& e, QVector<ConnBit>& out) {
  const auto& c = e.as<ConversionExpression>();
  if (c.operand().type->getBitWidth() == c.type->getBitWidth()) {
    return expandExprBits(c.operand(), out);
  }
  bool cok = false;
  const QString cn = constNormOf(e, cok);
  if (!cok) { return false; }
  return appendConstBits(cn, static_cast<int>(c.type->getBitWidth()), out);
}

bool expandNamed(const Expression& e, QVector<ConnBit>& out) {
  const Symbol* sym = e.getSymbolReference();
  if (sym == nullptr) { return false; }
  return appendWhole(e, *sym, out);
}

bool expandConcat(const Expression& e, QVector<ConnBit>& out) {
  for (const Expression* op : e.as<ConcatenationExpression>().operands()) {
    if (!expandExprBits(*op, out)) { return false; }
  }
  return true;
}

}  // namespace exprdetail

bool expandExprBits(const Expression& e, QVector<ConnBit>& out) {
  const ExpressionKind k = e.kind;
  if (k == ExpressionKind::Assignment) {
    return exprdetail::expandAssign(e, out);
  }
  if (k == ExpressionKind::Conversion) {
    return exprdetail::expandConv(e, out);
  }
  if (k == ExpressionKind::NamedValue ||
      k == ExpressionKind::HierarchicalValue) {
    return exprdetail::expandNamed(e, out);
  }
  if (k == ExpressionKind::ElementSelect ||
      k == ExpressionKind::RangeSelect) {
    return expandSelectExpr(e, out);
  }
  if (k == ExpressionKind::Concatenation) {
    return exprdetail::expandConcat(e, out);
  }
  bool cok = false;
  const QString cn = constNormOf(e, cok);
  if (!cok) { return false; }
  return appendConstBits(cn, static_cast<int>(e.type->getBitWidth()), out);
}

}  // namespace top::verify::slangdetail
#endif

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
