#include "sim/TbInternal.h"

namespace apb_demux {
namespace tbd {

QString maskLiteral(int n, int slaveIndex) {
  const int value = 1 << slaveIndex;
  return QString("%1'b%2").arg(n).arg(value, n, 2, QLatin1Char('0'));
}

QString addrLiteral(quint16 addr) {
  return QStringLiteral("16'h") +
      QString("%1").arg(addr, 4, 16, QLatin1Char('0')).toUpper();
}

QString reg32(quint32 value) {
  return QStringLiteral("32'h") +
      QString("%1").arg(value, 8, 16, QLatin1Char('0')).toUpper();
}

void appendDecls(QStringList& out, const ModuleUnit& unit,
                 const QVector<Row>& rows) {
  out << QStringLiteral("  reg          PSEL_M;");
  out << QStringLiteral("  reg  [15:0]  PADDR_M;");
  out << QStringLiteral("  wire         PREADY_M;");
  out << QStringLiteral("  wire [31:0]  PRDATA_M;");
  out << QStringLiteral("  wire         PSLVERR_M;");
  for (const Row& r : rows) {
    const QString a = r.algorithm;
    out << QString("  wire PSEL_%1;").arg(a);
    out << QString("  reg  PREADY_%1;").arg(a);
    out << QString("  reg  [31:0] PRDATA_%1;").arg(a);
    out << QString("  reg  PSLVERR_%1;").arg(a);
  }
  const int n = rows.size();
  QStringList busNames;
  for (int i = n - 1; i >= 0; --i) {
    busNames << QString("PSEL_") + rows.at(i).algorithm;
  }
  out << QString();
  out << QString("  wire [%1:0] psel_bus;").arg(n - 1);
  if (n == 1) {
    out << QString("  assign psel_bus = %1;").arg(busNames.at(0));
  } else {
    out << QString("  assign psel_bus = {%1};")
               .arg(busNames.join(QStringLiteral(", ")));
  }
  out << QStringLiteral("  integer errors;");
  out << QStringLiteral("  integer checks;");
  out << QString();
  out << QString("  %1 dut (").arg(unit.moduleName);
  QStringList conns;
  conns << ".PSEL_M(PSEL_M)" << ".PADDR_M(PADDR_M)"
        << ".PREADY_M(PREADY_M)" << ".PRDATA_M(PRDATA_M)"
        << ".PSLVERR_M(PSLVERR_M)";
  for (const Row& r : rows) {
    const QString a = r.algorithm;
    conns << QString(".PSEL_%1(PSEL_%1)").arg(a);
    conns << QString(".PREADY_%1(PREADY_%1)").arg(a);
    conns << QString(".PRDATA_%1(PRDATA_%1)").arg(a);
    conns << QString(".PSLVERR_%1(PSLVERR_%1)").arg(a);
  }
  for (int i = 0; i < conns.size(); ++i) {
    const QString comma = i + 1 < conns.size() ? QStringLiteral(",")
                                               : QString();
    out << QString("    %1%2").arg(conns.at(i), comma);
  }
  out << QStringLiteral("  );");
  out << QString();
}

}  // namespace tbd
}  // namespace apb_demux
