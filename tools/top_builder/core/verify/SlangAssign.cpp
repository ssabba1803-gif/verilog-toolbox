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

#ifdef TOP_VERIFY_HAS_SLANG

namespace top::verify::slangdetail {
namespace resdetail {

QString bitKey(const ConnBit& b) {
  return b.net + "#" + QString::number(b.bit);
}

// 연속 assign을 따라가 입력 포트가 보는 구동원(또는 출력 포트가 닿는
// 목적지) 비트를 찾는다. 최대 12단계.
ConnBit resolveOne(ConnBit b, bool isInput, const AssignMaps& maps) {
  for (int depth = 0; depth < 12; ++depth) {
    if (b.kind != ConnBit::Net) { return b; }
    const QHash<QString, ConnBit>& map =
        isInput ? maps.driverOf : maps.sinkOf;
    const auto it = map.constFind(bitKey(b));
    if (it == map.constEnd()) { return b; }
    b = it.value();
  }
  return b;
}

}  // namespace resdetail

void resolveBits(QVector<ConnBit>& bits, bool isInput, const AssignMaps& maps) {
  for (ConnBit& b : bits) {
    b = resdetail::resolveOne(b, isInput, maps);
  }
}

QString relName(const QString& path, const QString& rootPath) {
  const QString prefix = rootPath + ".";
  if (!path.startsWith(prefix)) { return path; }
  return path.mid(prefix.size());
}

}  // namespace top::verify::slangdetail
#endif
