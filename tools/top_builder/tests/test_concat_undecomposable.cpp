#include "concat_build_util.h"
#include "io/EditedWorkbook.h"
#include "generator/GenConcat.h"
#include "validator/ConnectionCheck.h"

#ifndef TOP_HAS_OPENXLSX_TEST
TEST(ConcatBuild, SkippedWithoutOpenXlsx) {
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
}
#else
using namespace cbx;

TEST(ConcatBuild, UndecomposableRowBlocksGeneration) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "undecomp");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"input", "8", "aa", "{bb,0}", "concat"}}, &topx::kConcatHeader, {
      {"aa", "[7:4]", "bb", "[3:0]", "선언", "wire"},
      {"aa", "분해 불가", "0", "", "", "skip"}}));
  ASSERT_TRUE(topx::makeBook(dir + "/su2_drv.xlsx", topx::kHeader5, {
      {"input", "4", "i_bb", "bb", "input"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(hasErrorNeedle(res, "분해 불가", "[Excel 파일 수정]"));
  EXPECT_FALSE(res.code.contains("_cat")) << res.code.toStdString();
}

TEST(ConcatBuild, BlankPortBitsRowBlocksGeneration) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "blankbits");
  ASSERT_TRUE(topx::makeBook(dir + "/su1_sub.xlsx", topx::kHeader5, {
      {"input", "8", "aa", "{bb,cc}", "concat"}}, &topx::kConcatHeader, {
      {"aa", "[7:4]", "bb", "[3:0]", "선언", "wire"},
      {"aa", "", "cc", "[3:0]", "선언", "wire"}}));
  ASSERT_TRUE(topx::makeBook(dir + "/su2_drv.xlsx", topx::kHeader5, {
      {"input", "4", "i_bb", "bb", "input"},
      {"input", "4", "i_cc", "cc", "input"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(hasErrorNeedle(res, "분해 불가", "[Excel 파일 수정]"));
  EXPECT_FALSE(res.code.contains("_cat")) << res.code.toStdString();
}

TEST(ConcatBuild, PlanConcatSkipsUndecomposablePort) {
  top::ModuleSource m;
  m.instanceName = "su1_sub";
  m.moduleName = "sub";
  top::InputRow row;
  row.excelRow = 2;
  row.direction = "input";
  row.bitDepth = "8";
  row.signal = "aa";
  row.topNet = "{bb,0}";
  row.topType = "concat";
  row.isConcat = true;
  m.rows = {row};
  top::ConcatRow r1{2, "aa", "[7:4]", "bb", "[3:0]", "선언", "wire"};
  top::ConcatRow r2{3, "aa", "분해 불가", "0", "", "", "skip"};
  m.concatRows = {r1, r2};
  const top::gen::ConcatOutput out = top::gen::planConcat({m}, {});
  EXPECT_TRUE(out.wireLines.isEmpty());
  EXPECT_TRUE(out.assignLines.isEmpty());
  EXPECT_TRUE(out.wireByRow.isEmpty());
}

#endif
