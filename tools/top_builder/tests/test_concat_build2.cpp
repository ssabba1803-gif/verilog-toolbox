#include "concat_build_util.h"
#include "io/EditedWorkbook.h"
#include "validator/ConnectionCheck.h"

#ifndef TOP_HAS_OPENXLSX_TEST
TEST(ConcatBuild, SkippedWithoutOpenXlsx) {
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
}
#else
using namespace cbx;

TEST(ConcatBuild, WireNameCollisionAddsSuffix) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "clash");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"input", "16", "aa", "{bb,cc,dd}", "concat"}}, &topx::kConcatHeader, {
      {"aa", "[15:8]", "bb", "[7:0]", "선언", "wire"},
      {"aa", "[7:4]", "cc", "[3:0]", "선언", "wire"},
      {"aa", "[3:0]", "dd", "[3:0]", "선언", "wire"}}));
  ASSERT_TRUE(topx::makeBook(dir + "/su2_drv.xlsx", topx::kHeader5, {
      {"input", "8", "i_bb", "bb", "input"},
      {"input", "4", "i_cc", "cc", "input"},
      {"input", "4", "i_dd", "dd", "input"},
      {"input", "8", "i_x", "su1_sub_aa_cat", "input"},
      {"input", "8", "i_y", "su1_sub_aa_cat_1", "input"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  expectNoErrors(res);
  ASSERT_TRUE(res.ok);
  EXPECT_TRUE(testutil::hasCode(res.code, "  wire [15:0] su1_sub_aa_cat_2;"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, "    .aa (su1_sub_aa_cat_2)"));
}

TEST(ConcatBuild, ConcatRowWithoutSheetIsUnconnected) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "nosheet");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"input", "8", "aa", "{bb,cc}", "concat"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(hasErrorNeedle(res, "연접 분해", "[Excel 파일 수정]"));
  const top::ConnectionSummary sum = top::checkConnections(res);
  EXPECT_EQ(sum.unconnected, 1);
  ASSERT_FALSE(sum.issues.isEmpty());
  EXPECT_TRUE(sum.issues.first().unconnected);
}

#endif
