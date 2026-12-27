#include "generator/VerilogInternal.h"

namespace mem {
namespace vgen {

QString romModel(const Config& cfg, const QVector<MemPort>& ports) {
  const QString clk = sigOf(ports, "clka");
  const QString en = sigOf(ports, "ena");
  const QString addr = sigOf(ports, "addra");
  const QString dout = sigOf(ports, "douta");
  const bool hasEn = !en.isEmpty();
  QStringList L;
  L << "  // Pure Verilog-2001 behavioral ROM: contents from $readmemh";
  L << QString("  reg %1mem [0:%2];").arg(rangeOf(cfg.width))
                                      .arg(cfg.depth - 1);
  L << "  " + regDecl("dout_r", cfg.width);
  L << "";
  L << "  initial begin";
  L << QString("    $readmemh(\"%1\", mem);").arg(cfg.moduleName + ".hex");
  L << "  end";
  L << "";
  L << QString("  always @(posedge %1) begin").arg(clk);
  if (hasEn) { L << QString("    if (%1) begin").arg(en); }
  const QString i1 = hasEn ? "      " : "    ";
  L << i1 + "dout_r <= mem[" + addr + "];";
  if (hasEn) { L << "    end"; }
  L << "  end";
  L << "";
  L << "  assign " + dout + " = dout_r;";
  return L.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace vgen
}  // namespace mem
