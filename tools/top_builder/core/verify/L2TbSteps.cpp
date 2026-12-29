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

void emitGroup(const Model& m, const QString& key, QStringList& out) {
  const Driver& d = m.drivers.at(m.driverIndex.value(key));
  const QVector<int> sinkIdx = m.groups.value(key);
  out << QString("    %1 = 1'b1;").arg(d.ref);
  out << "    #1;";
  for (int idx : sinkIdx) {
    const Sink& s = m.sinks.at(idx);
    out << checkCall("chk_net", s, QStringLiteral("1"));
  }
  out << QString("    %1 = 1'b0;").arg(d.ref);
  out << "    #1;";
  for (int idx : sinkIdx) {
    const Sink& s = m.sinks.at(idx);
    out << checkCall("chk_net", s, QStringLiteral("0"));
  }
}

}  // namespace

QString tbStepText(const Model& m) {
  QStringList out;
  emitInit(m, out);
  for (const Sink& s : m.sinks) {
    if (s.isConst) { out << checkCall("chk_const", s, s.constBit); }
  }
  for (const QString& key : m.groupOrder) { emitGroup(m, key, out); }
  for (const Sink& s : m.sinks) {
    if (!s.isConst && !s.hasDriver) { out << checkCall("chk_net", s, "0"); }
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
