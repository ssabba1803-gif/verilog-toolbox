#include <gtest/gtest.h>
#include <string>
#include "parser/VerilogPreflight.h"

using namespace vpe;

TEST(VerilogPreflightR3, AllowsGenerateForAndLocalparam) {
  const std::string src =
      "module t (input clk, output reg [7:0] q);\n"
      "  localparam [7:0] MASK = 8'hFF;\n"
      "  genvar i;\n"
      "  generate\n"
      "    for (i = 0; i < 8; i = i + 1) begin : g\n"
      "      always @(posedge clk) q[i] <= 1'b0;\n"
      "    end\n"
      "  endgenerate\n"
      "endmodule\n";
  const auto issues = checkVerilogSource(src);
  ASSERT_TRUE(issues.empty()) << issues[0].message;
}

TEST(VerilogPreflightR3, AllowsDefaultNettypeDirectives) {
  const std::string src =
      "`default_nettype none\n"
      "module t (input a, output y);\n"
      "  assign y = a;\n"
      "endmodule\n"
      "`default_nettype wire\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
}

TEST(VerilogPreflightR3, SvKeywordsAndOperatorsInsideStringsAreIgnored) {
  const std::string src =
      "module t (input a);\n"
      "  initial begin\n"
      "    $display(\"logic bit int interface ++ -- i++\");\n"
      "    // logic bit int always_ff i++\n"
      "    /* bit logic int ++ */\n"
      "  end\n"
      "endmodule\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
}

TEST(VerilogPreflightR3, EscapedQuoteInStringDoesNotEndSanitizing) {
  const std::string src =
      "module t (input a);\n"
      "  initial $display(\"say \\\"logic\\\" now\");\n"
      "endmodule\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
}
