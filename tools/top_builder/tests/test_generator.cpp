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
  expected += "// Modules: m1 (su1_m1), m2 (su2_m2)\n";
  expected += rule;
  expected += "module top (\n";
  expected += "  input  [7:0]       data_in ,  // TOP -> su1_m1\n";
  expected += "  input  [WIDTH-1:0] cfg_bus ,  // TOP -> su1_m1, su2_m2\n";
  expected += "  output [7:0]       data_out   // su2_m2 -> TOP\n";
  expected += ");\n\n";
  expected += "  wire [7:0] mid;  // su1_m1 -> su2_m2\n";
  expected += "\n";
  expected += "  m1 su1_m1 (\n";
  expected += "    .a    (data_in),  // TOP -> su1_m1\n";
  expected += "    .y    (mid)    ,  // su1_m1 -> su2_m2\n";
  expected += "    .flag (/*NC*/) ,  // NC\n";
  expected += "    .mode (4'hF)   ,  // const 4'hF\n";
  expected += "    .cfg  (cfg_bus)   // TOP -> su1_m1, su2_m2\n";
  expected += "  );\n";
  expected += "  m2 su2_m2 (\n";
  expected += "    .d     (mid)     ,  // su1_m1 -> su2_m2\n";
  expected += "    .q     (data_out),  // su2_m2 -> TOP\n";
  expected += "    .cfg_i (cfg_bus) ,  // TOP -> su1_m1, su2_m2\n";
  expected += "    .nc_o  (/*NC*/)     // NC\n";
  expected += "  );\n";
  expected += "endmodule\n";
  EXPECT_EQ(code, expected) << "\nACTUAL:\n" << code.toStdString();
}
