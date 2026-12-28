#include "concat_build_util.h"
#include "io/EditedWorkbook.h"
#include "validator/ConnectionCheck.h"

#ifndef TOP_HAS_OPENXLSX_TEST
TEST(ConcatBuild, SkippedWithoutOpenXlsx) {
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
}
#else
using namespace cbx;

TEST(ConcatBuild, EmptyNetBitsIsExcelError) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "emptybits");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"input", "8", "aa", "{bb}", "concat"}}, &topx::kConcatHeader, {
      {"aa", "[7:0]", "bb", "", "선언", "wire"}}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(hasErrorNeedle(res, "Net Bits가 비어 있습니다",
                             "[Excel 파일 수정]"));
}

TEST(ConcatBuild, OutputConstItemIsExcelError) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "outconst");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"output", "8", "o", "{ob,2'b0}", "concat"}}, &topx::kConcatHeader, {
      {"o", "[7:6]", "ob", "[7:6]", "선언", "wire"},
      {"o", "[5:0]", "2'b0", "", "상수", "const"}}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(hasErrorNeedle(res, "상수 항목", "[Excel 파일 수정]"));
  EXPECT_TRUE(hasErrorNeedle(res, "output", "[Excel 파일 수정]"));
}

TEST(ConcatBuild, CheckColumnIsNonBlockingWarning) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "check");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader7, {
      {"input", "1", "en", "en_test", "wire", "Top assign",
       "점검해 보세요: assign L88 (en_test = reg[4])"},
      {"output", "8", "y", "y_out", "output", "", ""}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  expectNoErrors(res);
  ASSERT_TRUE(res.ok) << res.code.toStdString();
  bool found = false;
  for (const top::LintWarning& w : res.warnings) {
    if (w.message.contains("Top 로직 연결 - 원본 L88 확인")) { found = true; }
  }
  EXPECT_TRUE(found);
}

#endif
