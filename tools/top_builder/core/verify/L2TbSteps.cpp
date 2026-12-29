#include "verify/L2Internal.h"
#include <QSet>

namespace top::verify::l2detail {
namespace {

void emitInit(const Model& m, QStringList& out) {
  out << "    l2_pass = 0; l2_fail = 0;";
  out << "    const_pass = 0; const_fail = 0; net_pass = 0; net_fail = 0;";
  QSet<QString> seen;
  for (const Driver& d : m.drivers) {
    if (seen.contains(d.initRef)) { continue; }
    seen.insert(d.initRef);
    out << QString("    %1 = %2;").arg(d.initRef, verilogZero(d.width));
  }
  out << "    #1;";
}

QString checkCall(const char* task, const Sink& s, const QString& exp) {
  return QString("    %1(%2, 1'b%3, \"%4\");").arg(task, s.ref, exp,
                                                  s.label);
}

// 한 구동원을 1로 올렸을 때: 기대 싱크만 1이고 나머지 모든 싱크는 0인지
// 싱크 벡터 하나를 기대 벡터와 ===로 비교한다(단락·다중 구동 검출).
void emitGroup(const Model& m, const QVector<int>& netIdx,
               const QString& key, QStringList& out) {
  const Driver& d = m.drivers.at(m.driverIndex.value(key));
  const QVector<int> sinkIdx = m.groups.value(key);
  const QString exp1 = expectedVec(m, netIdx, sinkIdx);
  out << QString("    %1 = 1'b1;").arg(d.ref);
  out << "    #1;";
  out << "    sample_vec;";
  out << QString("    chk_vec(%1);").arg(exp1);
  out << QString("    %1 = 1'b0;").arg(d.ref);
  out << "    #1;";
  out << "    sample_vec;";
  out << QString("    chk_vec(%1'b0);").arg(netIdx.size());
}

}  // namespace

QVector<int> netSinkOrder(const Model& m) {
  QVector<int> out;
  for (int i = 0; i < m.sinks.size(); ++i) {
    if (!m.sinks.at(i).isConst) { out.append(i); }
  }
  return out;
}

// netIdx 순서(0=LSB)의 기대 벡터. oneSinks에 든 싱크 비트만 1이다.
QString expectedVec(const Model& m, const QVector<int>& netIdx,
                    const QVector<int>& oneSinks) {
  QString bits;
  for (int j = netIdx.size() - 1; j >= 0; --j) {
    const bool one = oneSinks.contains(netIdx.at(j));
    bits += one ? QLatin1Char('1') : QLatin1Char('0');
  }
  return QString("%1'b%2").arg(netIdx.size()).arg(bits);
}

QString tbStepText(const Model& m) {
  QStringList out;
  emitInit(m, out);
  for (const Sink& s : m.sinks) {
    if (s.isConst) { out << checkCall("chk_const", s, s.constBit); }
  }
  const QVector<int> netIdx = netSinkOrder(m);
  if (!netIdx.isEmpty() && m.groupOrder.isEmpty()) {
    out << "    sample_vec;";
    out << QString("    chk_vec(%1'b0);").arg(netIdx.size());
  }
  for (const QString& key : m.groupOrder) {
    emitGroup(m, netIdx, key, out);
  }
  out << "    $display(\"L2_CLASS CONST: PASS %0d FAIL %0d\", "
         "const_pass, const_fail);";
  out << "    $display(\"L2_CLASS NET: PASS %0d FAIL %0d\", "
         "net_pass, net_fail);";
  out << "    $display(\"L2_SUMMARY: PASS %0d FAIL %0d\", "
         "l2_pass, l2_fail);";
  out << "    if (l2_fail == 0) $display(\"L2_RESULT: PASS\");";
  out << "    else $display(\"L2_RESULT: FAIL\");";
  out << "    $finish;";
  return out.join("\n");
}

}  // namespace top::verify::l2detail
