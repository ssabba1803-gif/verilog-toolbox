#include <gtest/gtest.h>
#include "bypass_test_util.h"
#include "generator/VerilogGenerator.h"
#include "validator/RuleResolver.h"

TEST(BypassCore, GeneratorKeepsPortsParamsAndBypassName) {
  bypass::Design d = bypasstest::sampleDesign();
  d.ports[3].bypassSpec.clear();
  d.ports[1].bitDepth = "WIDTH";
  d.ports[1].widthKnown = false;
  d.ports[1].widthExpr = "WIDTH";
  d.parameters = {"WIDTH"};
  d.paramValues.insert("WIDTH", 8);
  d.portText = "  input clk,\n  input [WIDTH-1:0] a,\n"
               "  input [3:0] b,\n  output [7:0] y,\n"
               "  output pready,\n  output [3:0] z,\n"
               "  output [7:0] v";
  d.ports[3].bypassSpec = "a";
  QVector<bypass::Rule> rules;
  QVector<bypass::SourceError> errors;
  ASSERT_TRUE(bypass::resolveRules(d, rules, errors));
  const QString code = bypass::generateBypassCode(d, rules);
  EXPECT_TRUE(code.contains("module m_bypass #(\n  parameter WIDTH = 8\n) ("));
  EXPECT_TRUE(code.contains("  input [WIDTH-1:0] a,"));
  EXPECT_TRUE(code.contains("  output [7:0] y"));
  EXPECT_TRUE(code.contains("  assign y = a;"));
  EXPECT_TRUE(code.contains("  assign pready = 1'b1;"));
  EXPECT_TRUE(code.contains("  assign z = {4{1'b0}};"));
  EXPECT_TRUE(code.endsWith("endmodule\n"));
}
