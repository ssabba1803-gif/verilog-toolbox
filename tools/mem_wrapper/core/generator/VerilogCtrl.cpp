#include "generator/VerilogInternal.h"

namespace mem {
namespace vgen {

QString ctrlModel(const Config& cfg, const QVector<MemPort>& ports) {
  const QString clk = sigOf(ports, "clk");
  const QString rst = sigOf(ports, "rst");
  const QString en = sigOf(ports, "en");
  const QString we = sigOf(ports, "we");
  const QString addr = sigOf(ports, "addr");
  const QString wdata = sigOf(ports, "wdata");
  const QString rdata = sigOf(ports, "rdata");
  const QString valid = sigOf(ports, "valid");
  const bool hasEn = !en.isEmpty();
  const QString zero = QString("%1'h0").arg(cfg.width);
  QStringList L;
  L << "  // Controller interface skeleton (behavioral stand-in for sim).";
  L << "  // SDRAM needs row/column addressing, precharge/refresh and";
  L << "  // controller timing; DRAM needs the controller to schedule them.";
  L << "  // FPGA_MEM builds use the MIG/AXI controller shown above.";
  L << QString("  reg %1mem [0:%2];").arg(rangeOf(cfg.width))
                                      .arg(cfg.depth - 1);
  L << "  " + regDecl("rdata_r", cfg.width);
  L << "  reg valid_r;";
  L << "";
  L << QString("  always @(posedge %1) begin").arg(clk);
  if (hasEn) { L << QString("    if (%1) begin").arg(rst); }
  else { L << QString("    if (%1) begin").arg(rst); }
  L << "      rdata_r <= " + zero + ";";
  L << "      valid_r <= 1'b0;";
  L << "    end else begin";
  if (hasEn) { L << QString("      if (%1) begin").arg(en); }
  const QString i1 = hasEn ? "        " : "      ";
  const QString i2 = i1 + "  ";
  L << i1 + "if (" + we + ") begin";
  L << i2 + "mem[" + addr + "] <= " + wdata + ";";
  L << i2 + "valid_r <= 1'b0;";
  L << i1 + "end else begin";
  L << i2 + "rdata_r <= mem[" + addr + "];";
  L << i2 + "valid_r <= 1'b1;";
  L << i1 + "end";
  if (hasEn) {
    L << "      end else begin";
    L << "        valid_r <= 1'b0;";
    L << "      end";
  }
  L << "    end";
  L << "  end";
  L << "";
  L << "  assign " + rdata + " = rdata_r;";
  L << "  assign " + valid + " = valid_r;";
  return L.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace vgen
}  // namespace mem
