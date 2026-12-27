#include "generator/VerilogInternal.h"

namespace mem {
namespace vgen {

QString sram2pModel(const Config& cfg, const QVector<MemPort>& ports) {
  const QString clkA = sigOf(ports, "clka");
  const QString enA = sigOf(ports, "ena");
  const QString weA = sigOf(ports, "wea");
  const QString addrA = sigOf(ports, "addra");
  const QString dinA = sigOf(ports, "dina");
  const QString clkB = sigOf(ports, "clkb");
  const QString enB = sigOf(ports, "enb");
  const QString addrB = sigOf(ports, "addrb");
  const QString doutB = sigOf(ports, "doutb");
  const bool hasEnA = !enA.isEmpty();
  const bool hasEnB = !enB.isEmpty();
  QStringList L;
  L << "  // Simple dual-port RAM behavioral model: A = write, B = read";
  L << QString("  reg %1mem [0:%2];").arg(rangeOf(cfg.width))
                                      .arg(cfg.depth - 1);
  L << "  " + regDecl("dout_r", cfg.width);
  L << "";
  L << QString("  always @(posedge %1) begin").arg(clkA);
  if (hasEnA) { L << QString("    if (%1) begin").arg(enA); }
  const QString a1 = hasEnA ? "      " : "    ";
  L << a1 + "if (" + weA + ") begin";
  L << a1 + "  mem[" + addrA + "] <= " + dinA + ";";
  L << a1 + "end";
  if (hasEnA) { L << "    end"; }
  L << "  end";
  L << "";
  L << QString("  always @(posedge %1) begin").arg(clkB);
  if (hasEnB) { L << QString("    if (%1) begin").arg(enB); }
  const QString b1 = hasEnB ? "      " : "    ";
  L << b1 + "dout_r <= mem[" + addrB + "];";
  if (hasEnB) { L << "    end"; }
  L << "  end";
  L << "";
  L << "  assign " + doutB + " = dout_r;";
  return L.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace vgen
}  // namespace mem
