#include "ConnectRefs.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/expressions/ConversionExpression.h>
#include <slang/ast/expressions/MiscExpressions.h>
#include <slang/ast/expressions/OperatorExpressions.h>
#include <slang/ast/expressions/SelectExpressions.h>
namespace hv {
namespace {

using namespace slang;
using namespace slang::ast;

bool constInt(const Expression& e, int& out) {
  const ConstantValue* cv = e.getConstant();
  if (cv == nullptr || !cv->isInteger()) { return false; }
  const auto v = cv->integer().as<int32_t>();
  out = v.value_or(0);
  return v.has_value();
}

std::string sliceText(int a, int b) {
  if (a == b) { return "[" + std::to_string(a) + "]"; }
  if (a < b) { return std::string(); }
  return "[" + std::to_string(a) + ":" + std::to_string(b) + "]";
}

void applySlice(const std::vector<ConnRef>& base, const std::string& slice,
                std::vector<ConnRef>& out) {
  for (ConnRef r : base) {
    if (r.slice.empty()) { r.slice = slice; }
    out.push_back(r);
  }
}

void collectElement(const ElementSelectExpression& e,
                    std::vector<ConnRef>& out) {
  int idx = 0;
  const bool ok = constInt(e.selector(), idx);
  std::vector<ConnRef> base;
  collectConnRefs(e.value(), base);
  applySlice(base, ok ? sliceText(idx, idx) : std::string(), out);
}

void collectRange(const RangeSelectExpression& e, std::vector<ConnRef>& out) {
  int l = 0;
  int r = 0;
  const bool ok = constInt(e.left(), l) && constInt(e.right(), r);
  std::vector<ConnRef> base;
  collectConnRefs(e.value(), base);
  applySlice(base, ok ? sliceText(l, r) : std::string(), out);
}
void collectConcat(const ConcatenationExpression& c,
                   std::vector<ConnRef>& out) {
  for (const Expression* op : c.operands()) { collectConnRefs(*op, out); }
}
}  // namespace

void collectConnRefs(const Expression& expr, std::vector<ConnRef>& out) {
  const ExpressionKind k = expr.kind;
  if (k == ExpressionKind::Conversion) {
    collectConnRefs(expr.as<ConversionExpression>().operand(), out);
    return;
  }
  if (k == ExpressionKind::Assignment) {
    collectConnRefs(expr.as<AssignmentExpression>().left(), out);
    return;
  }
  if (k == ExpressionKind::NamedValue ||
      k == ExpressionKind::HierarchicalValue) {
    out.push_back({expr.as<ValueExpressionBase>().symbol.getHierarchicalPath(),
                   std::string()});
    return;
  }
  if (k == ExpressionKind::ElementSelect) {
    collectElement(expr.as<ElementSelectExpression>(), out);
    return;
  }
  if (k == ExpressionKind::RangeSelect) {
    collectRange(expr.as<RangeSelectExpression>(), out);
    return;
  }
  if (k == ExpressionKind::Concatenation) {
    collectConcat(expr.as<ConcatenationExpression>(), out);
  }
}

}  // namespace hv
#endif
