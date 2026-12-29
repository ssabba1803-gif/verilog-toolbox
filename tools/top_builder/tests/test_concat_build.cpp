#include "concat_build_util.h"
#include "io/EditedWorkbook.h"
#include "validator/ConnectionCheck.h"

#ifndef TOP_HAS_OPENXLSX_TEST
TEST(ConcatBuild, SkippedWithoutOpenXlsx) {
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
}
#else
using namespace cbx;

TEST(ConcatBuild, InputConcatWireAssignAndInstance) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "in");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"input", "16", "aa", "{bb,cc,dd}", "concat"},
      {"output", "8", "y", "y_out", "output"}}, &topx::kConcatHeader, {
      {"aa", "[15:8]", "bb", "[7:0]", "선언", "wire"},
      {"aa", "[7:4]", "cc", "[3:0]", "선언", "wire"},
      {"aa", "[3:0]", "dd", "[3:0]", "선언", "wire"}}));
  ASSERT_TRUE(topx::makeBook(dir + "/su2_drv.xlsx", topx::kHeader5, {
      {"input", "8", "i_bb", "bb", "input"},
      {"input", "4", "i_cc", "cc", "input"},
      {"input", "4", "i_dd", "dd", "input"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  expectNoErrors(res);
  ASSERT_TRUE(res.ok);
  EXPECT_TRUE(testutil::hasCode(res.code, "  wire [15:0] su1_sub_aa_cat;"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign su1_sub_aa_cat[15:8] = bb[7:0];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign su1_sub_aa_cat[7:4]  = cc[3:0];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign su1_sub_aa_cat[3:0]  = dd[3:0];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, "    .aa (su1_sub_aa_cat),"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .y (y_out)"));
}

TEST(ConcatBuild, OutputConcatReversesDirection) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "out");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_out.xlsx", topx::kHeader5, {
      {"output", "16", "o", "{ob,oc,od}", "concat"}}, &topx::kConcatHeader, {
      {"o", "[15:8]", "ob", "[7:0]", "선언", "wire"},
      {"o", "[7:4]", "oc", "[3:0]", "선언", "wire"},
      {"o", "[3:0]", "od", "[3:0]", "선언", "wire"}}));
  ASSERT_TRUE(topx::makeBook(dir + "/su2_load.xlsx", topx::kHeader5, {
      {"input", "1", "clk", "clk", "input"},
      {"input", "8", "i1", "ob", "wire"},
      {"input", "4", "i2", "oc", "wire"},
      {"input", "4", "i3", "od", "wire"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  expectNoErrors(res);
  ASSERT_TRUE(res.ok);
  EXPECT_TRUE(testutil::hasCode(res.code, "  wire [15:0] su1_out_o_cat;"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign ob[7:0] = su1_out_o_cat[15:8];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign oc[3:0] = su1_out_o_cat[7:4];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign od[3:0] = su1_out_o_cat[3:0];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, "    .o (su1_out_o_cat)"));
}

#endif
