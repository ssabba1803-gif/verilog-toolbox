#include <gtest/gtest.h>
#include "builder/InstanceExpand.h"
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;

TEST(Instances, AutoNumberSuffixesNonClockNets) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "1", "clk", "clk", "input"),
      makeRow(3, "input", "1", "rst_n", "rst_n", "input"),
      makeRow(4, "input", "8", "din", "data_in", "input"),
      makeRow(5, "output", "8", "dout", "data_out", "output")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  opt.autoNumber = true;
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, errors);
  ASSERT_TRUE(errors.isEmpty());
  EXPECT_EQ(insts.at(0).rows.at(2).topNet, QString("data_in_0"));
  EXPECT_EQ(insts.at(1).rows.at(2).topNet, QString("data_in_1"));
  EXPECT_EQ(insts.at(1).rows.at(3).topNet, QString("data_out_1"));
  EXPECT_EQ(insts.at(1).rows.at(0).topNet, QString("clk"));
  EXPECT_EQ(insts.at(1).rows.at(1).topNet, QString("rst_n"));
  const top::NetCheckOutput chk = top::validateNets(insts, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  QString code, errText;
  ASSERT_TRUE(top::generateTop("top", insts, chk.nets, chk.params, code,
                               errText)) << errText.toStdString();
  EXPECT_TRUE(testutil::hasCode(code, ".din (data_in_0),"));
  EXPECT_TRUE(testutil::hasCode(code, ".din (data_in_1),"));
  EXPECT_TRUE(testutil::hasCode(code, ".dout (data_out_0)"));
  EXPECT_TRUE(testutil::hasCode(code, ".clk (clk),"));
  EXPECT_TRUE(testutil::hasCode(code, "input  [7:0] data_in_0,"));
  EXPECT_TRUE(testutil::hasCode(code, "output [7:0] data_out_1"));
}

TEST(Instances, PlaceholderWinsAndShareToggle) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "lane", {
      makeRow(2, "input", "1", "clk", "clk", "input"),
      makeRow(3, "input", "8", "din", "data_{i}", "input"),
      makeRow(4, "output", "8", "dout", "out_{i}", "output")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  opt.autoNumber = true;
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, errors);
  ASSERT_TRUE(errors.isEmpty());
  EXPECT_EQ(insts.at(1).rows.at(1).topNet, QString("data_1"));
  EXPECT_EQ(insts.at(1).rows.at(2).topNet, QString("out_1"));
  EXPECT_EQ(insts.at(0).rows.at(0).topNet, QString("clk"));
  top::InstanceOptions off;
  off.count = 2;
  off.autoNumber = true;
  off.shareClockReset = false;
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> insts2 =
      instutil::expandOne(def, off, errors2);
  ASSERT_TRUE(errors2.isEmpty());
  EXPECT_EQ(insts2.at(0).rows.at(0).topNet, QString("clk_0"));
  EXPECT_EQ(insts2.at(1).rows.at(0).topNet, QString("clk_1"));
}
