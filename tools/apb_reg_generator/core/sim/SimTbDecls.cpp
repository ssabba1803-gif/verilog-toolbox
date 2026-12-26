#include "sim/SimTbInternal.h"
#include <QStringList>

namespace apb {
namespace sim {
namespace {

QString signalRange(const RtlSignal& sig) {
  if (sig.scalar()) { return QString(); }
  return QString("[%1:%2]").arg(sig.msb).arg(sig.lsb);
}

}  // namespace

QString tbPreamble(const RtlDesign& design, const QString& moduleName) {
  QStringList lines;
  lines << "`timescale 1ns/1ps";
  lines << QString("module %1_tb;").arg(moduleName);
  lines << "  reg PCLK;";
  lines << "  reg PRESETn;";
  lines << "  reg PSEL;";
  lines << "  reg PENABLE;";
  lines << "  reg PWRITE;";
  lines << "  reg [8:0] PADDR;";
  lines << "  reg [31:0] PWDATA;";
  lines << "  reg [3:0] PSTRB;";
  lines << "  wire [31:0] PRDATA;";
  lines << "  wire PREADY;";
  lines << "  wire PSLVERR;";
  QStringList conns;
  conns << ".PCLK(PCLK)" << ".PRESETn(PRESETn)" << ".PSEL(PSEL)"
        << ".PENABLE(PENABLE)" << ".PWRITE(PWRITE)" << ".PADDR(PADDR)"
        << ".PWDATA(PWDATA)" << ".PSTRB(PSTRB)" << ".PRDATA(PRDATA)"
        << ".PREADY(PREADY)" << ".PSLVERR(PSLVERR)";
  for (const RtlSignal& sig : design.ports) {
    if (sig.direction == QLatin1String("internal")) { continue; }
    const QString range = signalRange(sig);
    const QString kind = sig.direction == QLatin1String("input")
        ? QStringLiteral("reg") : QStringLiteral("wire");
    if (range.isEmpty()) {
      lines << QString("  %1 %2;").arg(kind, sig.name);
    } else {
      lines << QString("  %1 %2 %3;").arg(kind, range, sig.name);
    }
    conns << QString(".%1(%1)").arg(sig.name);
  }
  lines << "  integer errors;";
  lines << "  integer checks;";
  lines << QString("  %1 dut (").arg(moduleName);
  lines << "    " + conns.join(",\n    ");
  lines << "  );";
  return lines.join("\n");
}

QString tbFooter() {
  QStringList lines;
  lines << "  always #5 PCLK = ~PCLK;";
  lines << "  initial begin";
  lines << "    #2000000;";
  lines << "    $display(\"APB_SIM_TIMEOUT\");";
  lines << "    $finish;";
  lines << "  end";
  lines << "endmodule";
  return lines.join("\n");
}

}  // namespace sim
}  // namespace apb
