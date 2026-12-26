#include "sim/SimTbInternal.h"
#include <QStringList>

namespace apb {
namespace sim {

QString tbTasks() {
  QStringList lines;
  lines << "  task apb_write;";
  lines << "    input [8:0] a;";
  lines << "    input [31:0] d;";
  lines << "    input [3:0] s;";
  lines << "    begin";
  lines << "      @(negedge PCLK);";
  lines << "      PSEL = 1; PENABLE = 0; PWRITE = 1; PADDR = a;";
  lines << "      PWDATA = d; PSTRB = s;";
  lines << "      @(negedge PCLK);";
  lines << "      PENABLE = 1;";
  lines << "      @(negedge PCLK);";
  lines << "      PSEL = 0; PENABLE = 0; PWRITE = 0; PSTRB = 0;";
  lines << "    end";
  lines << "  endtask";
  lines << "  task apb_read;";
  lines << "    input [8:0] a;";
  lines << "    output [31:0] d;";
  lines << "    begin";
  lines << "      @(negedge PCLK);";
  lines << "      PSEL = 1; PENABLE = 0; PWRITE = 0; PADDR = a;";
  lines << "      @(negedge PCLK);";
  lines << "      PENABLE = 1;";
  lines << "      #1 d = PRDATA;";
  lines << "      @(negedge PCLK);";
  lines << "      PSEL = 0; PENABLE = 0;";
  lines << "    end";
  lines << "  endtask";
  lines << "  task expect_word;";
  lines << "    input [8:0] a;";
  lines << "    input [31:0] exp;";
  lines << "    reg [31:0] got;";
  lines << "    begin";
  lines << "      apb_read(a, got);";
  lines << "      checks = checks + 1;";
  lines << "      if (got !== exp || PREADY !== 1'b1 || "
           "PSLVERR !== 1'b0) begin";
  lines << "        errors = errors + 1;";
  lines << "        $display(\"FAIL addr=%h exp=%h got=%h PREADY=%b "
           "PSLVERR=%b\",";
  lines << "                 a, exp, got, PREADY, PSLVERR);";
  lines << "      end";
  lines << "    end";
  lines << "  endtask";
  return lines.join("\n");
}

}  // namespace sim
}  // namespace apb
