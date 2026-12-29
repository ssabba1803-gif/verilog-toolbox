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
  out << QStringLiteral("      M_PSEL = 1'b1; M_PADDR = addr; #1;");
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
  out << QStringLiteral("      M_PSEL = 1'b1; M_PADDR = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QStringLiteral("      if (psel_bus !== mask || "
                        "M_PREADY !== exp_ready ||");
  out << QStringLiteral("          M_PRDATA !== exp_rdata || "
                        "M_PSLVERR !== exp_err) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL RESP addr=0x%04h "
                        "psel=%b ready=%b rdata=%h err=%b\", addr, "
                        "psel_bus, M_PREADY, M_PRDATA, M_PSLVERR);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  out << QStringLiteral("  task check_unmapped;");
  out << QStringLiteral("    input [15:0] addr;");
  out << QStringLiteral("    begin");
  out << QStringLiteral("      M_PSEL = 1'b1; M_PADDR = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QString("      if (psel_bus !== {%1{1'b0}} || "
                 "M_PREADY !== 1'b1 ||").arg(n);
  out << QStringLiteral("          M_PRDATA !== 32'h0 || "
                        "M_PSLVERR !== 1'b0) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL UNMAPPED addr=0x%04h "
                        "psel=%b ready=%b rdata=%h err=%b\", addr, "
                        "psel_bus, M_PREADY, M_PRDATA, M_PSLVERR);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
  out << QStringLiteral("  task check_nosel;");
  out << QStringLiteral("    input [15:0] addr;");
  out << QStringLiteral("    begin");
  out << QStringLiteral("      M_PSEL = 1'b0; M_PADDR = addr; #1;");
  out << QStringLiteral("      checks = checks + 1;");
  out << QString("      if (psel_bus !== {%1{1'b0}} || "
                 "M_PREADY !== 1'b1 ||").arg(n);
  out << QStringLiteral("          M_PRDATA !== 32'h0 || "
                        "M_PSLVERR !== 1'b0) begin");
  out << QStringLiteral("        errors = errors + 1;");
  out << QStringLiteral("        $display(\"FAIL M_PSEL=0 addr=0x%04h "
                        "psel=%b\", addr, psel_bus);");
  out << QStringLiteral("      end");
  out << QStringLiteral("    end");
  out << QStringLiteral("  endtask");
  out << QString();
}

}  // namespace tbd
}  // namespace apb_demux
