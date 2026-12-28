#include "TopLinkConnect.h"

#ifdef VPE_HAS_SLANG
#include <vector>
#include "TopLinkRefsInternal.h"
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/expressions/ConversionExpression.h>
#include <slang/ast/expressions/MiscExpressions.h>
#include <slang/ast/expressions/OperatorExpressions.h>
#include <slang/ast/expressions/SelectExpressions.h>
#include <slang/numeric/ConstantValue.h>

namespace vpe {
namespace topdetail {
using namespace slang;
using namespace slang::ast;

bool refConstInt(const Expression& e, int& out) {
  const ConstantValue* cv = e.getConstant();
  if (cv == nullptr || !cv->isInteger()) { return false; }
  const auto v = cv->integer().as<int32_t>();
  out = v.value_or(0);
  return v.has_value();
}

void appendRefs(const std::vector<NetRef>& base, std::vector<NetRef>& out) {
  out.insert(out.end(), base.begin(), base.end());
}

void applyBitRange(const std::vector<NetRef>& base, int selLo, int selHi,
                   std::vector<NetRef>& out) {
  const int lo0 = selLo < selHi ? selLo : selHi;
  const int hi0 = selLo < selHi ? selHi : selLo;
  for (NetRef r : base) {
    const int off = r.lo < 0 ? 0 : r.lo;
    r.lo = off + lo0;
    r.hi = off + hi0;
    out.push_back(r);
  }
}

void collectConnRefs(const Expression& expr, std::vector<NetRef>& out) {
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
                   -1, -1});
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
    for (const Expression* op : expr.as<ConcatenationExpression>().operands()) {
      collectConnRefs(*op, out);
    }
  }
}
}  // namespace topdetail
}  // namespace vpe
#endif
