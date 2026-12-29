#include "sim/StaticCheck.h"
#include "sim/TopCheck.h"

namespace apb_demux {
namespace {

QString hexLit(quint16 value) {
  return QStringLiteral("16'h") +
      QString("%1").arg(value, 4, 16, QLatin1Char('0')).toUpper();
}

void checkDefines(const DemuxResult& res, QStringList& probs) {
  for (const Row& r : res.rows) {
    const QString base = QString("`define %1 %2")
                             .arg(r.defineBase, hexLit(r.base));
    const QString end = QString("`define %1  %2")
                            .arg(r.defineEnd, hexLit(r.end));
    if (!res.globalDefine.contains(base + "\n")) {
      probs << QString("global_define.vh 누락: %1").arg(base);
    }
    if (!res.globalDefine.contains(end + "\n")) {
      probs << QString("global_define.vh 누락: %1 (%2)").arg(end, r.defineEnd);
    }
  }
}

void checkPureAssign(const ModuleUnit& unit, QStringList& probs) {
  const QString& v = unit.verilog;
  if (v.contains(QStringLiteral("always"))) {
    probs << unit.moduleName + ": always 블록 금지(순수 assign만)";
  }
  if (v.contains(QStringLiteral("output reg"))) {
    probs << unit.moduleName + ": output reg 금지(assign-only)";
  }
  const QStringList starts = {
      QStringLiteral("assign PREADY_M  = "),
      QStringLiteral("assign PRDATA_M  = "),
      QStringLiteral("assign PSLVERR_M = "),
      QStringLiteral("PSEL_M,"),
      QStringLiteral("PADDR_M,"),
      QStringLiteral("output wire")};
  for (const QString& s : starts) {
    if (!v.contains(s)) {
      probs << QString("%1: 필수 포트/assign 누락 (%2)").arg(unit.moduleName, s);
    }
  }
}

void checkPorts(const ModuleUnit& unit, const QVector<Row>& rows,
                QStringList& probs) {
  const QString& v = unit.verilog;
  if (!v.contains(QStringLiteral("`include \"global_define.vh\""))) {
    probs << unit.moduleName + ": global_define.vh include 누락";
  }
  if (!v.contains(QString("module %1 (").arg(unit.moduleName))) {
    probs << unit.moduleName + ": module 선언 누락";
  }
  checkPureAssign(unit, probs);
  for (const Row& r : rows) {
    const QString a = r.algorithm;
    const QStringList ports = {"PSEL_" + a, "PREADY_" + a, "PRDATA_" + a,
                               "PSLVERR_" + a};
    for (const QString& p : ports) {
      if (!v.contains(p)) {
        probs << QString("%1: 슬레이브 포트 %2 누락").arg(unit.moduleName, p);
      }
    }
    const QString assign = QString(
        "assign PSEL_%1 = PSEL_M && (PADDR_M >= `APB_%2_BASE) && "
        "(PADDR_M <= `APB_%2_END);").arg(a, a.toUpper());
    if (!v.contains(assign)) {
      probs << QString("%1: PSEL assign 불일치 (%2)")
                   .arg(unit.moduleName, a);
    }
    const QStringList mux = {
        QString("PSEL_%1 ? PREADY_%1").arg(a),
        QString("PSEL_%1 ? PRDATA_%1").arg(a),
        QString("PSEL_%1 ? PSLVERR_%1").arg(a)};
    for (const QString& m : mux) {
      if (!v.contains(m)) {
        probs << QString("%1: 응답 먹스 연결 불일치 (%2)")
                     .arg(unit.moduleName, a);
      }
    }
  }
  const QStringList defaults = {" : 1'b1;", " : 32'h0;", " : 1'b0;"};
  for (const QString& d : defaults) {
    if (!v.contains(d)) {
      probs << QString("%1: 미매핑 기본값 누락 (%2)")
                   .arg(unit.moduleName, d);
    }
  }
}

}  // namespace

QStringList staticConsistencyProblems(const DemuxResult& res) {
  QStringList probs;
  if (!res.ok) {
    probs << QStringLiteral("결과가 ok=false 입니다(검증 오류가 있는 코드)");
    return probs;
  }
  checkDefines(res, probs);
  for (const ModuleUnit& unit : res.modules) {
    QVector<Row> rows;
    for (int idx : unit.rowIndexes) { rows.append(res.rows.at(idx)); }
    checkPorts(unit, rows, probs);
  }
  probs << topConsistencyProblems(res);
  return probs;
}

}  // namespace apb_demux
