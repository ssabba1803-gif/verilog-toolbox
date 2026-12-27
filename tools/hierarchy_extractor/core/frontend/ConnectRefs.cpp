#include "ConnectRefs.h"
#ifdef HIER_HAS_SLANG
#include "ConnectSelect.h"
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/expressions/ConversionExpression.h>
#include <slang/ast/expressions/MiscExpressions.h>
#include <slang/ast/expressions/OperatorExpressions.h>
#include <slang/ast/expressions/SelectExpressions.h>

namespace hv {
namespace {

using namespace slang;
using namespace slang::ast;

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
