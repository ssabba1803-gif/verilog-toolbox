#include "generator/GenFpga.h"
#include "validator/ClockResetNames.h"
#include "validator/FpgaRules.h"

namespace top {
namespace gen {

QStringList resetReplBases(const QVector<ModuleSource>& modules) {
  QStringList bases;
  for (const ModuleSource& m : modules) {
    for (const InputRow& row : m.rows) {
      if (!row.valid || !isAutoResetReg(row, nullptr)) { continue; }
      const QString base = row.topNet.trimmed();
      if (!bases.contains(base)) { bases << base; }
    }
  }
  return bases;
}

QString resetClockName(const QVector<NetInfo>& nets, bool* ambiguous) {
  if (ambiguous != nullptr) { *ambiguous = false; }
  QStringList cands;
  for (const NetInfo& net : nets) {
    if (net.topType != QLatin1String("input")) { continue; }
    if (!isClockName(net.name)) { continue; }
    if (!cands.contains(net.name)) { cands << net.name; }
  }
  if (cands.size() == 1) { return cands.first(); }
  if (ambiguous != nullptr) { *ambiguous = true; }
  return QStringLiteral("clk");
}

QString resetReplBlock(const QString& base, const QString& clk) {
  QString out = QStringLiteral("`ifdef USE_FPGA\n");
  for (int i = 1; i <= 4; ++i) {
    out += QStringLiteral("  (* dont_touch = \"true\" *) reg %1%2;\n")
               .arg(base).arg(i);
  }
  out += QStringLiteral("\n");
  out += QStringLiteral("  always @(posedge %1 or negedge %2) begin\n")
             .arg(clk, base);
  out += QStringLiteral("    if (!%1) begin\n").arg(base);
  for (int i = 1; i <= 4; ++i) {
    out += QStringLiteral("      %1%2 <= 1'b0;\n").arg(base).arg(i);
  }
  out += QStringLiteral("    end else begin\n");
  for (int i = 1; i <= 4; ++i) {
    out += QStringLiteral("      %1%2 <= 1'b1;\n").arg(base).arg(i);
  }
  out += QStringLiteral("    end\n");
  out += QStringLiteral("  end\n");
  out += QStringLiteral("`endif\n");
  return out;
}

}  // namespace gen
}  // namespace top
