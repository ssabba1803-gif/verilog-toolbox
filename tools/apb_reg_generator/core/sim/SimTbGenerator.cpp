#include "sim/SimTbGenerator.h"
#include "sim/SimTbInternal.h"

namespace apb {
namespace sim {

QString buildBitTestbench(const RtlDesign& design, const QString& moduleName) {
  QString out = tbPreamble(design, moduleName);
  out += "\n" + tbTasks() + "\n";
  out += "  initial begin\n";
  out += "    PCLK = 0; PRESETn = 0; PSEL = 0; PENABLE = 0; PWRITE = 0;\n";
  out += "    PADDR = 9'h000; PWDATA = 32'h00000000; PSTRB = 4'h0;\n";
  out += "    errors = 0; checks = 0;\n";
  for (const RtlSignal& sig : design.ports) {
    if (sig.direction != QLatin1String("input")) { continue; }
    out += QString("    %1 = 0;\n").arg(sig.name);
  }
  out += "    #20; PRESETn = 1;\n";
  out += "    #5;\n";
  out += buildCheckSteps(design);
  out += "    $display(\"APB_SIM_RESULT checks=%0d errors=%0d\", checks, "
         "errors);\n";
  out += "    if (errors == 0) $display(\"APB_SIM_PASS\");\n";
  out += "    else $display(\"APB_SIM_FAIL\");\n";
  out += "    $finish;\n";
  out += "  end\n";
  out += tbFooter() + "\n";
  return out;
}

}  // namespace sim
}  // namespace apb
