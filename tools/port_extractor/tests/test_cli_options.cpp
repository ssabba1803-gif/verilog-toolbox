#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "../cli/CliOptions.h"

TEST(CliOptions, ParsesTopAndDefines) {
  CliOptionsResult r = parseCli(
      {"port_extract.exe", "a.v", "--top", "top", "-DW=8", "-D", "DEPTH=4"});
  ASSERT_TRUE(r.ok);
  ASSERT_EQ(r.config.inputFiles.size(), 1u);
  EXPECT_EQ(r.config.inputFiles[0], "a.v");
  ASSERT_EQ(r.config.topModules.size(), 1u);
  EXPECT_EQ(r.config.topModules[0], "top");
  EXPECT_EQ(r.config.defines.at("W"), "8");
  EXPECT_EQ(r.config.defines.at("DEPTH"), "4");
}

TEST(CliOptions, TopEqualsAndFlagDefine) {
  CliOptionsResult r = parseCli({"p", "--top=mod_a", "한글 경로.v", "-DWIDE"});
  ASSERT_TRUE(r.ok);
  ASSERT_EQ(r.config.topModules.size(), 1u);
  EXPECT_EQ(r.config.topModules[0], "mod_a");
  EXPECT_EQ(r.config.inputFiles[0], "한글 경로.v");
  EXPECT_EQ(r.config.defines.at("WIDE"), "1");
}

TEST(CliOptions, TopFileOption) {
  CliOptionsResult r = parseCli({"p", "sub.v", "--top-file", "top.v"});
  ASSERT_TRUE(r.ok);
  EXPECT_EQ(r.config.topFile, "top.v");
  CliOptionsResult r2 = parseCli({"p", "sub.v", "--top-file=rtl/top.v"});
  ASSERT_TRUE(r2.ok);
  EXPECT_EQ(r2.config.topFile, "rtl/top.v");
}

TEST(CliOptions, OutDirOrXlsxFile) {
  CliOptionsResult r = parseCli({"p", "sub.v", "--out", "outdir"});
  ASSERT_TRUE(r.ok);
  EXPECT_EQ(r.config.outputDir, "outdir");
  EXPECT_EQ(r.config.outputName, "");
  CliOptionsResult r2 = parseCli({"p", "sub.v", "--out=out/u.xlsx"});
  ASSERT_TRUE(r2.ok);
  EXPECT_EQ(r2.config.outputName, "u");
  EXPECT_NE(r2.config.outputDir.find("out"), std::string::npos);
}

TEST(CliOptions, HelpAndErrors) {
  EXPECT_TRUE(parseCli({"p", "--help"}).help);
  CliOptionsResult none = parseCli({"p"});
  EXPECT_FALSE(none.ok);
  EXPECT_FALSE(none.error.empty());
  EXPECT_FALSE(parseCli({"p", "a.v", "b.v"}).ok);
  CliOptionsResult bad = parseCli({"p", "a.v", "--unknown"});
  EXPECT_FALSE(bad.ok);
  EXPECT_NE(bad.error.find("--unknown"), std::string::npos);
  EXPECT_FALSE(parseCli({"p", "--top"}).ok);
}
