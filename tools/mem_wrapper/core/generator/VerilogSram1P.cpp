#include "generator/VerilogInternal.h"

namespace mem {
namespace vgen {

QString sram1pModel(const Config& cfg, const QVector<MemPort>& ports) {
  const QString clk = sigOf(ports, "clka");
  const QString en = sigOf(ports, "ena");
  const QString we = sigOf(ports, "wea");
  const QString addr = sigOf(ports, "addra");
  const QString din = sigOf(ports, "dina");
  const QString dout = sigOf(ports, "douta");
  const bool hasEn = !en.isEmpty();
  const QString i1 = hasEn ? "      " : "    ";
  const QString i2 = i1 + "  ";
  QStringList L;
  L << "  // Pure Verilog-2001 behavioral model (simulation / non-IP flow)";
  L << QString("  reg %1mem [0:%2];").arg(rangeOf(cfg.width))
                                      .arg(cfg.depth - 1);
  L << "  " + regDecl("dout_r", cfg.width);
  L << "";
  L << QString("  always @(posedge %1) begin").arg(clk);
  if (hasEn) { L << QString("    if (%1) begin").arg(en); }
  L << i1 + "if (" + we + ") begin";
  if (cfg.mode == QLatin1String("WRITE_FIRST")) {
    L << i2 + "mem[" + addr + "] <= " + din + ";";
    L << i2 + "dout_r <= " + din + ";";
  } else if (cfg.mode == QLatin1String("NO_CHANGE")) {
    L << i2 + "mem[" + addr + "] <= " + din + ";";
  } else {
    L << i2 + "dout_r <= mem[" + addr + "];";
    L << i2 + "mem[" + addr + "] <= " + din + ";";
  }
  L << i1 + "end else begin";
  L << i2 + "dout_r <= mem[" + addr + "];";
  L << i1 + "end";
  if (hasEn) { L << "    end"; }
  L << "  end";
  L << "";
  L << "  assign " + dout + " = dout_r;";
  return L.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace vgen
}  // namespace mem
