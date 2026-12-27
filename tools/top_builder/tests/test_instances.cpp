#include <gtest/gtest.h>
#include "builder/InstanceExpand.h"
#include "builder/InstanceOptions.h"
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;

TEST(Instances, AutoNamesKeepLegacyForSingle) {
  top::InstanceOptions opt;
  EXPECT_EQ(top::autoInstanceName(1, "fifo", 0, 1), QString("u_su1_fifo"));
  EXPECT_EQ(top::autoInstanceName(1, "fifo", 0, 2),
            QString("u_su1_fifo_0"));
  EXPECT_EQ(top::autoInstanceName(1, "fifo", 1, 2),
            QString("u_su1_fifo_1"));
  EXPECT_EQ(top::effectiveInstanceNames(1, "fifo", opt),
            (QStringList{"u_su1_fifo"}));
  opt.count = 2;
  EXPECT_EQ(top::effectiveInstanceNames(1, "fifo", opt),
            (QStringList{"u_su1_fifo_0", "u_su1_fifo_1"}));
  opt.names = {"left", "", "extra"};
  EXPECT_EQ(top::effectiveInstanceNames(1, "fifo", opt),
            (QStringList{"left", "u_su1_fifo_1"}));
}

TEST(Instances, SharedClockResetFansOutToBothInstances) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "1", "clk", "clk", "input"),
      makeRow(3, "input", "1", "rst_n", "rst_n", "input"),
      makeRow(4, "input", "8", "din", "din", "input")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  ASSERT_EQ(insts.size(), 2);
  EXPECT_EQ(insts.at(0).instanceName, QString("u_su1_fifo_0"));
  EXPECT_EQ(insts.at(1).instanceName, QString("u_su1_fifo_1"));
  EXPECT_EQ(insts.at(0).instanceId, 1);
  EXPECT_EQ(insts.at(1).instanceId, 2);
  EXPECT_EQ(insts.at(1).rows.at(0).topNet, QString("clk"));
  EXPECT_EQ(insts.at(1).rows.at(2).topNet, QString("din"));
  const top::NetCheckOutput chk = top::validateNets(insts, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  ASSERT_EQ(chk.nets.size(), 3);
  EXPECT_EQ(chk.nets.at(0).uses.size(), 2);
  QString code, errText;
  ASSERT_TRUE(top::generateTop("top", insts, chk.nets, chk.params, code,
                               errText)) << errText.toStdString();
  EXPECT_TRUE(code.contains("fifo u_su1_fifo_0 ("));
  EXPECT_TRUE(code.contains("fifo u_su1_fifo_1 ("));
  EXPECT_EQ(code.count("  input  clk,"), 1);
}
