#include "sim/TopCheck.h"
#include "validator/SubTopRules.h"

namespace apb_demux {
namespace {

void checkHeader(const QString& v, QStringList& probs) {
  if (!v.contains(QStringLiteral("`include \"global_define.vh\""))) {
    probs << QStringLiteral("apb_demux_top: global_define.vh include 누락");
  }
  if (!v.contains(QStringLiteral("module apb_demux_top ("))) {
    probs << QStringLiteral("apb_demux_top: module 선언 누락");
  }
  const QStringList masters = {"PSEL_M", "PADDR_M", "PREADY_M", "PRDATA_M",
                               "PSLVERR_M"};
  for (const QString& m : masters) {
    if (!v.contains(m)) {
      probs << QString("apb_demux_top: 마스터 포트 %1 누락").arg(m);
    }
  }
  if (v.contains(QStringLiteral("always"))) {
    probs << QStringLiteral("apb_demux_top: always 블록 금지(순수 assign만)");
  }
  if (v.contains(QStringLiteral("output reg"))) {
    probs << QStringLiteral("apb_demux_top: output reg 금지(assign-only)");
  }
}

void checkSubSelect(const DemuxResult& res, const QString& v,
                    const QString& sub, QStringList& probs) {
  const QStringList ports = {"PSEL_" + sub, "PREADY_" + sub,
                             "PRDATA_" + sub, "PSLVERR_" + sub};
  for (const QString& p : ports) {
    if (!v.contains(p)) {
      probs << QString("apb_demux_top: SubTop 포트 %1 누락").arg(p);
    }
  }
  const QString sel =
      QString("assign PSEL_%1 = PSEL_M && (").arg(sub);
  if (!v.contains(sel)) {
    probs << QString("apb_demux_top: PSEL_%1 선택 assign 누락").arg(sub);
  }
  const QVector<int> unique = subrules::uniqueRows(res, sub);
  for (int idx : unique) {
    const QString pfx = definePrefix(res.rows.at(idx).algorithm);
    const QString term =
        QString("(PADDR_M >= `%1_BASE && PADDR_M <= `%1_END)").arg(pfx);
    if (!v.contains(term)) {
      probs << QString("apb_demux_top: %1 주소 조건 누락 (%2)")
                   .arg(sub, res.rows.at(idx).algorithm);
    }
  }
  if (!v.contains(QString("PSEL_%1 ? PREADY_%1").arg(sub)) ||
      !v.contains(QString("PSEL_%1 ? PRDATA_%1").arg(sub)) ||
      !v.contains(QString("PSEL_%1 ? PSLVERR_%1").arg(sub))) {
    probs << QString("apb_demux_top: 응답 먹스 연결 불일치 (%1)").arg(sub);
  }
}

void checkMuxDefaults(const QString& v, QStringList& probs) {
  const QStringList starts = {"assign PREADY_M  = ", "assign PRDATA_M  = ",
                              "assign PSLVERR_M = "};
  for (const QString& s : starts) {
    if (!v.contains(s)) {
      probs << QString("apb_demux_top: 응답 assign 누락 (%1)").arg(s);
    }
  }
  const QStringList defaults = {" : 1'b1;", " : 32'h0;", " : 1'b0;"};
  for (const QString& d : defaults) {
    if (!v.contains(d)) {
      probs << QString("apb_demux_top: 미매핑 기본값 누락 (%1)").arg(d);
    }
  }
}

}  // namespace

QStringList topConsistencyProblems(const DemuxResult& res) {
  QStringList probs;
  const QString& v = res.topVerilog;
  if (v.isEmpty()) {
    probs << QStringLiteral("apb_demux_top.v 내용이 비어 있습니다");
    return probs;
  }
  checkHeader(v, probs);
  for (const QString& sub : res.subTops) {
    checkSubSelect(res, v, sub, probs);
  }
  checkMuxDefaults(v, probs);
  return probs;
}

}  // namespace apb_demux
