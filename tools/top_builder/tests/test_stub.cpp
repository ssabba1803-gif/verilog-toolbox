#include <gtest/gtest.h>
#include "generator/SubmoduleStub.h"
#include "test_util.h"

TEST(SubmoduleStub, PortsWidthsAndParamsMatch) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> rows = {
      testutil::makeRow(2, "input", "8", "a", "din", "input"),
      testutil::makeRow(3, "output", "WIDTH", "y", "dout", "output"),
      testutil::makeRow(4, "input", "1", "en", "en", "input")};
  const top::ModuleSource m =
      testutil::makeModule(1, "fifo", rows, errors);
  const QString text = top::submoduleStubText(m, {"WIDTH", "UNUSED"});
  EXPECT_TRUE(text.contains("module fifo #(parameter WIDTH = 8) (\n"));
  EXPECT_TRUE(text.contains("  input wire [7:0] a,\n"));
  EXPECT_TRUE(text.contains("  output wire [WIDTH-1:0] y,\n"));
  EXPECT_TRUE(text.contains("  input wire en\n"));
  EXPECT_TRUE(text.contains(");\nendmodule\n"));
  EXPECT_EQ(text.count("endmodule"), 1);
  EXPECT_FALSE(text.contains("UNUSED"));
}

TEST(SubmoduleStub, DedupesSameModuleName) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> rows = {
      testutil::makeRow(2, "input", "8", "a", "din", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "fifo", rows, errors),
      testutil::makeModule(2, "fifo", rows, errors),
      testutil::makeModule(3, "mon", rows, errors)};
  const QMap<QString, QString> files = top::buildSubmoduleStubs(mods, {});
  EXPECT_EQ(files.size(), 2);
  EXPECT_TRUE(files.contains("fifo_stub.v"));
  EXPECT_TRUE(files.contains("mon_stub.v"));
  EXPECT_TRUE(files.value("fifo_stub.v").contains("module fifo ("));
}
