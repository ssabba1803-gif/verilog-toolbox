#include "sim/TbTopInternal.h"
#include "sim/TbInternal.h"

namespace apb_demux {
namespace tbdt {

void appendTasks(QStringList& out, const DemuxResult& res) {
  const int n = res.subTops.size();
  out << QStringLiteral("  task set_idle;");
  out << QStringLiteral("    begin");
  for (int i = 0; i < n; ++i) {
    const QString sub = res.subTops.at(i);
    const quint32 noisy = 0xDEAD0001u + static_cast<quint32>(i);
    out << QString("      PREADY_%1 = 1'b0; PRDATA_%1 = %2; "
                   "PSLVERR_%1 = 1'b1;")
                 .arg(sub, tbd::reg32(noisy));
  }
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  out << QStringLiteral("  task check_sel;");
  out << QStringLiteral("    input [15:0] addr;");
  out << QString("    input [%1:0] mask;").arg(n - 1);
  out << QStringLiteral("    begin");
  out << QStringLiteral("      PSEL_M = 1'b1; PADDR_M = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QStringLiteral("      if (psel_bus !== mask) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL PSEL addr=0x%04h "
                        "psel=%b expected=%b\", addr, psel_bus, mask);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  out << QStringLiteral("  task check_resp;");
  out << QStringLiteral("    input [15:0] addr;");
  out << QString("    input [%1:0] mask;").arg(n - 1);
  out << QStringLiteral("    input [31:0] exp_rdata;");
  out << QStringLiteral("    input exp_ready;");
  out << QStringLiteral("    input exp_err;");
  out << QStringLiteral("    begin");
  out << QStringLiteral("      PSEL_M = 1'b1; PADDR_M = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QStringLiteral("      if (psel_bus !== mask || "
                        "PREADY_M !== exp_ready ||");
  out << QStringLiteral("          PRDATA_M !== exp_rdata || "
                        "PSLVERR_M !== exp_err) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL RESP addr=0x%04h "
                        "psel=%b ready=%b rdata=%h err=%b\", addr, ");
  out << QStringLiteral("psel_bus, PREADY_M, PRDATA_M, PSLVERR_M);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  const QString zero = QString("{%1{1'b0}}").arg(n);
  for (const QString& name : {QStringLiteral("check_unmapped"),
                             QStringLiteral("check_nosel")}) {
    const QString pselVal = name == QLatin1String("check_unmapped")
                                ? QStringLiteral("1'b1")
                                : QStringLiteral("1'b0");
    out << QString("  task %1;").arg(name);
    out << QStringLiteral("    input [15:0] addr;");
    out << QStringLiteral("    begin");
    out << QString("      PSEL_M = %1; PADDR_M = addr; #1;").arg(pselVal);
    out << QStringLiteral("      checks = checks + 1;");
    out << QString("      if (psel_bus !== %1 || PREADY_M !== 1'b1 ||")
                 .arg(zero);
    out << QStringLiteral("          PRDATA_M !== 32'h0 || "
                          "PSLVERR_M !== 1'b0) begin");
    out << QStringLiteral("        errors = errors + 1;");
    out << QStringLiteral("        $display(\"FAIL addr=0x%04h psel=%b\", "
                          "addr, psel_bus);");
    out << QStringLiteral("      end");
    out << QStringLiteral("    end");
    out << QStringLiteral("  endtask");
    out << QString();
  }
}

}  // namespace tbdt
}  // namespace apb_demux
