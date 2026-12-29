#include <gtest/gtest.h>
#include <QString>
#include "verify/TopBuildCli.h"

TEST(TopCliParse, ParsesAllOptionsAndCommaExcel) {
  const top::verify::TopBuildOptions o = top::verify::parseTopBuildOptions(
      {"--excel", "a.xlsx,b.xlsx", "--top", "my_top", "--out", "o.v",
       "--verify", "--verify-external=ext.v", "--emit-l2-tb", "tb.v",
       "--report", "r.txt", "--sim", "--strict"});
  ASSERT_TRUE(o.ok) << o.error.toStdString();
  EXPECT_EQ(o.excel.size(), 2);
  EXPECT_EQ(o.topName, QString("my_top"));
  EXPECT_EQ(o.outTop, QString("o.v"));
  EXPECT_TRUE(o.verify);
  EXPECT_EQ(o.externalTop, QString("ext.v"));
  EXPECT_EQ(o.emitL2Tb, QString("tb.v"));
  EXPECT_EQ(o.report, QString("r.txt"));
  EXPECT_TRUE(o.sim);
  EXPECT_TRUE(o.strict);
}

TEST(TopCliParse, CheckTopAliasAndTimeout) {
  const auto o = top::verify::parseTopBuildOptions(
      {"--folder", "dir", "--check-top", "old.v", "--timeout=1234"});
  ASSERT_TRUE(o.ok) << o.error.toStdString();
  EXPECT_EQ(o.excel, QStringList({"dir"}));
  EXPECT_EQ(o.externalTop, QString("old.v"));
  EXPECT_EQ(o.timeoutMs, 1234);
}

TEST(TopCliParse, HelpAndErrors) {
  EXPECT_TRUE(top::verify::parseTopBuildOptions({"--help"}).help);
  const auto unknown = top::verify::parseTopBuildOptions({"--nope"});
  EXPECT_FALSE(unknown.ok);
  const auto missingVal = top::verify::parseTopBuildOptions({"--excel"});
  EXPECT_FALSE(missingVal.ok);
  const auto badTimeout =
      top::verify::parseTopBuildOptions({"--timeout", "0"});
  EXPECT_FALSE(badTimeout.ok);
}

TEST(TopCliRun, HelpExitZeroAndInputErrorExitTwo) {
  const auto help = top::verify::executeTopBuildCli({"--help"});
  EXPECT_EQ(help.exitCode, 0);
  EXPECT_TRUE(help.output.contains("top_build"));
  const auto missing = top::verify::executeTopBuildCli({"--verify"});
  EXPECT_EQ(missing.exitCode, 2);
  EXPECT_TRUE(missing.output.contains("--excel"));
  const auto unknown = top::verify::executeTopBuildCli({"--nope"});
  EXPECT_EQ(unknown.exitCode, 2);
  const auto badExt = top::verify::executeTopBuildCli(
      {"--excel", "x", "--verify-external", "/no/such/file.v"});
  EXPECT_EQ(badExt.exitCode, 2);
}
