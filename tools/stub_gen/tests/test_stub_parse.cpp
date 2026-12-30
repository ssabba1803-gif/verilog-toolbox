#include <gtest/gtest.h>
#include <QString>
#include "parser/StubParser.h"
#include "stub_test_util.h"

TEST(StubParse, AnsiPortsAndParameterWidths) {
  const QString text = stubtest::fixtureText("video_apb.v");
  ASSERT_FALSE(text.isEmpty());
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(text, d)) << d.error.toStdString();
  EXPECT_EQ(d.moduleName, QString("video_apb"));
  EXPECT_TRUE(d.headerText.startsWith("module video_apb #("));
  EXPECT_TRUE(d.headerText.endsWith(");"));
  EXPECT_EQ(d.ports.size(), 17);
  const stub::Port* clk = stubtest::findPort(d, "clk");
  ASSERT_NE(clk, nullptr);
  EXPECT_EQ(clk->dir, stub::Dir::Input);
  EXPECT_EQ(clk->widthBits, 1);
  const stub::Port* prdata = stubtest::findPort(d, "prdata");
  ASSERT_NE(prdata, nullptr);
  EXPECT_EQ(prdata->dir, stub::Dir::Output);
  EXPECT_TRUE(prdata->isReg);
  EXPECT_EQ(prdata->widthBits, 32);
  EXPECT_EQ(prdata->range, QString("[31:0]"));
  const stub::Port* data = stubtest::findPort(d, "data_o");
  ASSERT_NE(data, nullptr);
  EXPECT_EQ(data->widthBits, 8);
  EXPECT_EQ(data->range, QString("[DATA_W-1:0]"));
  const stub::Port* status = stubtest::findPort(d, "status_o");
  ASSERT_NE(status, nullptr);
  EXPECT_EQ(status->widthBits, 18);
}

TEST(StubParse, NonAnsiPortsAndBodyParameter) {
  const QString text = stubtest::fixtureText("simple_comb.v");
  ASSERT_FALSE(text.isEmpty());
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(text, d)) << d.error.toStdString();
  EXPECT_EQ(d.moduleName, QString("simple_comb"));
  ASSERT_EQ(d.ports.size(), 6);
  EXPECT_EQ(d.ports.at(0).name, QString("a"));
  EXPECT_EQ(d.ports.at(0).dir, stub::Dir::Input);
  const stub::Port* bus = stubtest::findPort(d, "bus_o");
  ASSERT_NE(bus, nullptr);
  EXPECT_EQ(bus->dir, stub::Dir::Output);
  EXPECT_EQ(bus->widthBits, 4);
  ASSERT_FALSE(d.extraDecls.isEmpty());
  EXPECT_TRUE(d.extraDecls.join(" ").contains("parameter BUS_W = 4;"));
}

TEST(StubParse, MissingModuleReportsError) {
  stub::StubDesign d;
  EXPECT_FALSE(stub::parseModule("assign x = y;\n", d));
  EXPECT_FALSE(d.ok);
  EXPECT_FALSE(d.error.isEmpty());
}

TEST(StubParse, CommentedOutPortIsIgnored) {
  const QString text =
      "module cmt (\n"
      "  input wire clk, // clk\n"
      "  /* input wire ghost, */\n"
      "  output wire y\n"
      ");\n"
      "endmodule\n";
  stub::StubDesign d;
  ASSERT_TRUE(stub::parseModule(text, d)) << d.error.toStdString();
  EXPECT_EQ(d.ports.size(), 2);
  EXPECT_EQ(stubtest::findPort(d, "ghost"), nullptr);
  EXPECT_NE(stubtest::findPort(d, "y"), nullptr);
}
