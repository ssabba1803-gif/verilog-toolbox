#include <gtest/gtest.h>
#include "generator/ConstraintDraft.h"
#include "parser/TopNameRule.h"
#include "parser/VerilogKeywords.h"
#include "validator/ClockResetLint.h"
#include "validator/NetValidator.h"
#include "test_util.h"

TEST(R3ClockReset, EnableSuffixAndBurstAreNotClockOrReset) {
  EXPECT_FALSE(top::isClockName("clk_en"));
  EXPECT_FALSE(top::isClockName("clk_enable"));
  EXPECT_FALSE(top::isClockName("CLOCK_EN"));
  EXPECT_FALSE(top::isClockName("clkEn"));
  EXPECT_TRUE(top::isClockName("clk"));
  EXPECT_TRUE(top::isClockName("sys_clk"));
  EXPECT_TRUE(top::isClockName("CLOCK_50"));
  EXPECT_TRUE(top::isClockName("clk_i"));
  EXPECT_TRUE(top::isClockName("pclk"));
  EXPECT_FALSE(top::isResetName("burst_len"));
  EXPECT_FALSE(top::isResetName("first_data"));
  EXPECT_FALSE(top::isResetName("rst_en"));
  EXPECT_TRUE(top::isResetName("rst_n"));
  EXPECT_TRUE(top::isResetName("rstn"));
  EXPECT_TRUE(top::isResetName("nrst"));
  EXPECT_TRUE(top::isResetName("PRESETn"));
  EXPECT_TRUE(top::isResetName("aresetn"));
  EXPECT_TRUE(top::isResetName("srst"));
  EXPECT_TRUE(top::isResetName("sys_reset"));
}

TEST(R3ClockReset, ClockEnableNetIsNotReportedAsSecondClock) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {testutil::makeModule(1, "m1",
      {testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
       testutil::makeRow(3, "input", "1", "clk_en", "clk_en", "input"),
       testutil::makeRow(4, "input", "1", "rst_n", "rst_n", "input")},
      errors)};
  ASSERT_TRUE(errors.isEmpty());
  EXPECT_TRUE(top::checkClockResetLint(mods).isEmpty());
}

TEST(R3ClockReset, ConstraintDraftKeepsClockEnableAsInputDelay) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {testutil::makeModule(1, "m1",
      {testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
       testutil::makeRow(3, "input", "1", "clk_en", "clk_en", "input"),
       testutil::makeRow(4, "input", "1", "rst_n", "rst_n", "input")},
      errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty());
  const QString sdc = top::buildConstraintDraft("top", chk.nets, false);
  EXPECT_TRUE(sdc.contains(QStringLiteral("[get_ports {clk}]")));
  EXPECT_FALSE(sdc.contains(QStringLiteral(
      "create_clock -name <TODO: clock_name> -period <TODO: period_ns> "
      "[get_ports {clk_en}]")));
  EXPECT_TRUE(sdc.contains(QStringLiteral(
      "set_input_delay -clock <TODO: clock_name> -max <TODO: input_delay_ns> "
      "[get_ports {clk_en}]")));
}

TEST(R3ClockReset, ConstraintDraftKeepsDollarNameInsideBraces) {
  top::NetInfo clk;
  clk.name = QStringLiteral("clk$1");
  clk.topType = "input";
  clk.bitDepth = "1";
  const QString xdc = top::buildConstraintDraft("top", {clk}, true);
  EXPECT_TRUE(xdc.contains(QStringLiteral("[get_ports {clk$1}]")));
}

TEST(R3Names, Verilog2001KeywordsRejectedButSvOnlyWordsAllowed) {
  for (const char* kw : {"wire", "module", "endmodule", "input", "inout",
                         "reg", "tri", "wand", "genvar", "localparam",
                         "assign", "always", "begin", "generate",
                         "specify", "primitive", "config", "cell",
                         "instance", "strong1", "pullup", "notif1"}) {
    EXPECT_FALSE(top::topModuleNameError(QString::fromLatin1(kw)).isEmpty())
        << kw;
    EXPECT_FALSE(top::isVerilogIdentifier(QString::fromLatin1(kw))) << kw;
  }
  for (const char* svOnly : {"logic", "bit", "int", "byte", "unique"}) {
    EXPECT_TRUE(top::isVerilogIdentifier(QString::fromLatin1(svOnly)))
        << svOnly;
  }
}
