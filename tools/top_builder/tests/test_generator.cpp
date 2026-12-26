#include <gtest/gtest.h>
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"
#include "test_util.h"

TEST(Generator, BuildsFullTopModuleInOrder) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "8", "a", "data_in", "input"),
      testutil::makeRow(3, "output", "8", "y", "mid", "wire"),
      testutil::makeRow(4, "output", "1", "flag", "NC", ""),
      testutil::makeRow(5, "input", "4", "mode", "4'hF", "const"),
      testutil::makeRow(6, "input", "WIDTH", "cfg", "cfg_bus", "input")};
  QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire"),
      testutil::makeRow(3, "output", "8", "q", "data_out", "output"),
      testutil::makeRow(4, "input", "WIDTH", "cfg_i", "cfg_bus", "input"),
      testutil::makeRow(5, "output", "1", "nc_o", "NC", "nc")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", r1, errors),
      testutil::makeModule(2, "m2", r2, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err))
      << err.toStdString();
  const QString rule = "// " + QString(70, QLatin1Char('-')) + "\n";
  QString expected = rule;
  expected += "// Verilog Toolbox - Top Builder (Verilog-2001)\n";
  expected += "// Top module: top\n";
  expected += "// Parameters used: WIDTH\n";
  expected += "// Source files: su1_m1.xlsx, su2_m2.xlsx\n";
  expected += "// Modules: m1 (u_su1_m1), m2 (u_su2_m2)\n";
  expected += rule;
  expected += "module top (\n";
  expected += "  input  [7:0] data_in,\n";
  expected += "  input  [WIDTH-1:0] cfg_bus,\n";
  expected += "  output [7:0] data_out\n";
  expected += ");\n\n";
  expected += "  wire [7:0] mid;\n";
  expected += "\n";
  expected += "  m1 u_su1_m1 (\n";
  expected += "    .a (data_in),\n";
  expected += "    .y (mid),\n";
  expected += "    .flag (),\n";
  expected += "    .mode (4'hF),\n";
  expected += "    .cfg (cfg_bus)\n";
  expected += "  );\n";
  expected += "  m2 u_su2_m2 (\n";
  expected += "    .d (mid),\n";
  expected += "    .q (data_out),\n";
  expected += "    .cfg_i (cfg_bus),\n";
  expected += "    .nc_o ()\n";
  expected += "  );\n";
  expected += "endmodule\n";
  EXPECT_EQ(code, expected);
}
