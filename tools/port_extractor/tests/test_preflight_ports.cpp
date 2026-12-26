#include <gtest/gtest.h>
#include <string>
#include "parser/VerilogPreflight.h"

using namespace vpe;

TEST(VerilogPreflight, AllowsInternalArraysAndWordSelect) {
  const std::string src =
      "module top (input [7:0] a, output reg [3:0] y);\n"
      "  reg [7:0] m [0:1][0:1];\n"
      "  wire [7:0] mem [0:3];\n"
      "  assign y = mem[a][7:0];\n"
      "endmodule\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
  const auto nonAnsi = checkVerilogSource(
      "module top (a);\n  input [3:0][7:0] a;\nendmodule\n");
  EXPECT_FALSE(nonAnsi.empty());
}

TEST(VerilogPreflight, PortNamesAreCaseSensitive) {
  const std::string src =
      "module top (\n"
      "  input [7:0] INT,\n"
      "  output Priority,\n"
      "  input do,\n"
      "  output ref,\n"
      "  input sequence\n"
      ");\n"
      "endmodule\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
  EXPECT_FALSE(checkVerilogSource(
      "module top (ref [7:0] d);\nendmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module top (input a);\n  initial begin\n"
      "    do begin end while (a);\n  end\nendmodule\n").empty());
}

TEST(VerilogPreflight, SvKeywordWithPackedRangeIsRejected) {
  const auto logicRange = checkVerilogSource(
      "module top (input logic [7:0] a);\nendmodule\n");
  EXPECT_FALSE(logicRange.empty());
  EXPECT_NE(logicRange[0].message.find("logic"), std::string::npos);
  EXPECT_FALSE(checkVerilogSource(
      "module top (output bit [3:0] y);\nendmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module top (input a);\n  logic [7:0] q;\nendmodule\n").empty());
  // 이름 자리( , ; )= )의 단어는 Verilog-2005 식별자로 허용한다.
  EXPECT_TRUE(checkVerilogSource(
      "module top (input logic, output wire [7:0] q);\nendmodule\n").empty());
  EXPECT_TRUE(checkVerilogSource(
      "module top (input a);\n  wire bit = a;\nendmodule\n").empty());
}

TEST(VerilogPreflight, NonAnsiPortListRefAndDotConnAreNames) {
  EXPECT_TRUE(checkVerilogSource(
      "module m (ref);\n  output ref;\nendmodule\n").empty());
  EXPECT_TRUE(checkVerilogSource(
      "module m (a, ref);\n  input a; output ref;\nendmodule\n").empty());
  EXPECT_TRUE(checkVerilogSource(
      "module t; wire ref; sub u (.p(ref)); endmodule\n").empty());
  // SV 방향 지정자 ref 는 계속 차단한다.
  EXPECT_FALSE(checkVerilogSource(
      "module t; task foo(ref a); endtask endmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module t; task foo(ref int b); endtask endmodule\n").empty());
}

TEST(VerilogPreflight, IncDecOperatorOnlyRejectsSvContext) {
  const std::string ok =
      "module t; wire a, b; assign y = a--b; assign z = a++b;\n"
      "  initial x = ++i;\nendmodule\n";
  EXPECT_TRUE(checkVerilogSource(ok).empty());
  EXPECT_FALSE(checkVerilogSource(
      "module t; initial i++; endmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module t; initial i--; endmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module t; integer i;\n"
      "  initial for (i = 0; i < 4; ++i) x = i;\nendmodule\n").empty());
}
