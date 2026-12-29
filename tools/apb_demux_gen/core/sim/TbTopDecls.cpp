#include "sim/TbTopInternal.h"
#include "sim/TbInternal.h"
#include "validator/SubTopRules.h"

namespace apb_demux {
namespace tbdt {
namespace {

void appendDut(QStringList& out, const DemuxResult& res) {
  int n = res.subTops.size();
  out << QString("  wire [%1:0] psel_bus;").arg(n - 1);
  if (n == 1) {
    out << QString("  assign psel_bus = PSEL_%1;").arg(res.subTops.at(0));
  } else {
    QStringList names;
    for (int i = n - 1; i >= 0; --i) {
      names << QString("PSEL_") + res.subTops.at(i);
    }
    out << QString("  assign psel_bus = {%1};")
               .arg(names.join(QStringLiteral(", ")));
  }
  out << QStringLiteral("  integer errors;");
  out << QStringLiteral("  integer checks;");
  out << QString();
  out << QStringLiteral("  apb_demux_top dut (");
  QStringList conns;
  conns << ".PSEL_M(PSEL_M)" << ".PADDR_M(PADDR_M)"
        << ".PREADY_M(PREADY_M)" << ".PRDATA_M(PRDATA_M)"
        << ".PSLVERR_M(PSLVERR_M)";
  for (const QString& sub : res.subTops) {
    conns << QString(".PSEL_%1(PSEL_%1)").arg(sub);
    conns << QString(".PREADY_%1(PREADY_%1)").arg(sub);
    conns << QString(".PRDATA_%1(PRDATA_%1)").arg(sub);
    conns << QString(".PSLVERR_%1(PSLVERR_%1)").arg(sub);
  }
  for (int i = 0; i < conns.size(); ++i) {
    const QString comma = i + 1 < conns.size() ? QStringLiteral(",")
                                               : QString();
    out << QString("    %1%2").arg(conns.at(i), comma);
  }
  out << QStringLiteral("  );");
  out << QString();
}

}  // namespace

QString maskAt(const DemuxResult& res, quint16 addr) {
  const int n = res.subTops.size();
  QString bits;
  for (int i = n - 1; i >= 0; --i) {
    const QVector<int> u = subrules::uniqueRows(res, res.subTops.at(i));
    bool hit = false;
    for (int idx : u) {
      if (res.rows.at(idx).inRange(addr)) { hit = true; }
    }
    bits.append(hit ? QLatin1Char('1') : QLatin1Char('0'));
  }
  return QString("%1'b%2").arg(n).arg(bits);
}

QVector<SubRow> uniqueSlaves(const DemuxResult& res) {
  QVector<SubRow> out;
  for (int s = 0; s < res.subTops.size(); ++s) {
    const QVector<int> u = subrules::uniqueRows(res, res.subTops.at(s));
    for (int idx : u) {
      SubRow sr;
      sr.subIdx = s;
      sr.rowIdx = idx;
      out.append(sr);
    }
  }
  return out;
}

void appendDecls(QStringList& out, const DemuxResult& res) {
  out << QStringLiteral("  reg          PSEL_M;");
  out << QStringLiteral("  reg  [15:0]  PADDR_M;");
  out << QStringLiteral("  wire         PREADY_M;");
  out << QStringLiteral("  wire [31:0]  PRDATA_M;");
  out << QStringLiteral("  wire         PSLVERR_M;");
  for (const QString& sub : res.subTops) {
    out << QString("  wire PSEL_%1;").arg(sub);
    out << QString("  reg  PREADY_%1;").arg(sub);
    out << QString("  reg  [31:0] PRDATA_%1;").arg(sub);
    out << QString("  reg  PSLVERR_%1;").arg(sub);
  }
  out << QString();
  appendDut(out, res);
}

}  // namespace tbdt
}  // namespace apb_demux
