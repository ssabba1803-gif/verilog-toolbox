#include <QStringList>
#include "generator/TbGenInternal.h"

namespace tb {
namespace gen {

QString initialLines(const TbDesign& design, const Detected& d) {
  QStringList lines;
  lines << "  initial begin";
  lines << QString("    $dumpfile(\"tb_%1.vcd\");").arg(design.moduleName);
  lines << QString("    $dumpvars(0, tb_%1);").arg(design.moduleName);
  if (d.clock != nullptr) {
    lines << QString("    %1 = 1'b0;").arg(d.clock->name);
  } else {
    lines << "    tb_clk = 1'b0;";
  }
  for (const TbPort& p : design.ports) {
    if (!p.isInput() || &p == d.clock || &p == d.reset) { continue; }
    lines << QString("    %1 = 0;").arg(p.name);
  }
  lines << "    apply_reset();";
  lines << "    wait_cycles(4);";
  lines << "    $display(\"TB_SKELETON_DONE\");";
  lines << "    $finish;";
  lines << "  end";
  return lines.join("\n");
}

QString taskLines(const TbDesign& design, const Detected& d) {
  Q_UNUSED(design);
  const QString clk = d.clock != nullptr ? d.clock->name
                                         : QStringLiteral("tb_clk");
  QStringList lines;
  lines << "";
  if (d.clock != nullptr) {
    lines << QString("  always #(CLK_PERIOD/2) %1 <= ~%1;").arg(clk);
  } else {
    lines << "  always #(CLK_PERIOD/2) tb_clk <= ~tb_clk;";
  }
  lines << "";
  lines << "  task apply_reset;";
  lines << "    begin";
  if (d.reset != nullptr) {
    const QString active = d.resetActiveLow ? "1'b0" : "1'b1";
    const QString idle = d.resetActiveLow ? "1'b1" : "1'b0";
    lines << QString("      // 리셋 %1: %2")
                 .arg(d.reset->name, d.resetActiveLow ? "0에서 동작"
                                                      : "1에서 동작");
    lines << QString("      %1 = %2;").arg(d.reset->name, active);
    lines << QString("      repeat (4) @(posedge %1);").arg(clk);
    lines << QString("      %1 = %2;").arg(d.reset->name, idle);
    lines << QString("      @(posedge %1);").arg(clk);
  } else {
    lines << "      // 리셋 포트가 감지되지 않아 대기만 합니다.";
    lines << "      #(CLK_PERIOD * 4);";
  }
  lines << "    end";
  lines << "  endtask";
  lines << "  task wait_cycles;";
  lines << "    input [31:0] n;";
  lines << "    begin";
  lines << QString("      repeat (n) @(posedge %1);").arg(clk);
  lines << "    end";
  lines << "  endtask";
  return lines.join("\n");
}

}  // namespace gen
}  // namespace tb
