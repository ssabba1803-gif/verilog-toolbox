#include "sim/TbInternal.h"

namespace apb_demux {
namespace tbd {

void appendTasks(QStringList& out, const QVector<Row>& rows) {
  const int n = rows.size();
  out << QStringLiteral("  task set_idle;");
  out << QStringLiteral("    begin");
  for (int i = 0; i < n; ++i) {
    const QString a = rows.at(i).algorithm;
    const quint32 noisy = 0xDEAD0001u + static_cast<quint32>(i);
    out << QString("      PREADY_%1 = 1'b0; PRDATA_%1 = %2; "
                   "PSLVERR_%1 = 1'b1;")
                 .arg(a, reg32(noisy));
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
                        "psel=%b ready=%b rdata=%h err=%b\", addr, "
                        "psel_bus, PREADY_M, PRDATA_M, PSLVERR_M);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  out << QStringLiteral("  task check_unmapped;");
  out << QStringLiteral("    input [15:0] addr;");
  out << QStringLiteral("    begin");
  out << QStringLiteral("      PSEL_M = 1'b1; PADDR_M = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QString("      if (psel_bus !== {%1{1'b0}} || "
                 "PREADY_M !== 1'b1 ||").arg(n);
  out << QStringLiteral("          PRDATA_M !== 32'h0 || "
                        "PSLVERR_M !== 1'b0) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL UNMAPPED addr=0x%04h "
                        "psel=%b ready=%b rdata=%h err=%b\", addr, "
                        "psel_bus, PREADY_M, PRDATA_M, PSLVERR_M);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  out << QStringLiteral("  task check_nosel;");
  out << QStringLiteral("    input [15:0] addr;");
  out << QStringLiteral("    begin");
  out << QStringLiteral("      PSEL_M = 1'b0; PADDR_M = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QString("      if (psel_bus !== {%1{1'b0}} || "
                 "PREADY_M !== 1'b1 ||").arg(n);
  out << QStringLiteral("          PRDATA_M !== 32'h0 || "
                        "PSLVERR_M !== 1'b0) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL PSEL_M=0 addr=0x%04h "
                        "psel=%b\", addr, psel_bus);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
}

}  // namespace tbd
}  // namespace apb_demux
