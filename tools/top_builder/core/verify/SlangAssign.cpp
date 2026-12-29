#include "verify/SlangShared.h"

#ifdef TOP_VERIFY_HAS_SLANG
#include <slang/ast/Expression.h>
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/symbols/MemberSymbols.h>

namespace top::verify::slangdetail {
namespace assigndetail {

using namespace slang::ast;

QString keyOf(const ConnBit& b) {
  return b.net + "#" + QString::number(b.bit);
}

// Top Builder가 만든 연접 와이어(<inst>_<port>_cat)만 assign 연결을 따른다.
bool isCatWire(const QString& path) {
  return path.section('.', -1).contains(QLatin1String("_cat"));
}

void recordPair(const ConnBit& l, const ConnBit& r, AssignMaps& maps) {
  if (isCatWire(l.net)) { maps.driverOf.insert(keyOf(l), r); }
  if (r.kind == ConnBit::Net && isCatWire(r.net)) {
    maps.sinkOf.insert(keyOf(r), l);
  }
}

// LSB를 맞춰 좌변 비트별 RHS 비트를 driverOf/sinkOf에 기록한다.
void pairBits(const QVector<ConnBit>& lhs, const QVector<ConnBit>& rhs,
              AssignMaps& maps) {
  const int n = static_cast<int>(lhs.size());
  for (int k = 0; k < n; ++k) {
    const int li = n - 1 - k;
    const int ri = static_cast<int>(rhs.size()) - 1 - k;
    if (ri < 0) { break; }
    if (lhs[li].kind != ConnBit::Net) { continue; }
    recordPair(lhs[li], rhs[ri], maps);
  }
}

}  // namespace assigndetail

void collectAssign(const slang::ast::ContinuousAssignSymbol& ca,
                   AssignMaps& maps) {
  using namespace slang::ast;
  const Expression& e = ca.getAssignment();
  if (e.kind != ExpressionKind::Assignment) { return; }
  const auto& a = e.as<AssignmentExpression>();
  QVector<ConnBit> lhs;
  QVector<ConnBit> rhs;
  if (!expandExprBits(a.left(), lhs)) { return; }
  if (!expandExprBits(a.right(), rhs)) { return; }
  if (lhs.isEmpty() || rhs.isEmpty()) { return; }
  assigndetail::pairBits(lhs, rhs, maps);
}

}  // namespace top::verify::slangdetail
#endif
