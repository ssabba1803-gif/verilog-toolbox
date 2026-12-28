#include "concat_build_util.h"
#include "io/EditedWorkbook.h"
#include "validator/ConnectionCheck.h"

#ifndef TOP_HAS_OPENXLSX_TEST
TEST(ConcatBuild, SkippedWithoutOpenXlsx) {
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
}
#else
using namespace cbx;

TEST(ConcatBuild, SavePreservesConcatSheetAndCheckColumn) {
  QTemporaryDir tmp;
  const QString dir = makeFolder(tmp, "save");
  const QString src = dir + "/su1_sub.xlsx";
  ASSERT_TRUE(topx::makeBook(src, topx::kHeader7, {
      {"input", "1", "en", "en_test", "wire", "Top assign",
       "점검해 보세요: assign L88 (en_test = reg[4])"},
      {"output", "8", "y", "y_out", "output", "", ""},
      {"input", "8", "p", "{q,r}", "concat", "", ""}},
      &topx::kConcatHeader, {
      {"p", "[7:4]", "q", "[3:0]", "선언", "wire"},
      {"p", "[3:0]", "r", "[3:0]", "선언", "wire"}}));
  const QString outDir = makeFolder(tmp, "saved");
  const QString dst = outDir + "/su1_sub.xlsx";
  top::FileRowEdits edits;
  edits.insert(3, top::RowEdit{"z_out", "output", QString(), QString()});
  QString backup, err;
  ASSERT_TRUE(top::saveEditedWorkbook(src, dst, edits, false, backup, err))
      << err.toStdString();
  ASSERT_TRUE(topx::makeBook(outDir + "/su2_drv.xlsx", topx::kHeader5, {
      {"output", "4", "dq", "q", "wire"},
      {"output", "4", "dr", "r", "wire"}}, nullptr, {}));
  const top::BuildResult res = top::buildFromFolder(outDir, "top");
  const top::ModuleSource* saved = nullptr;
  for (const top::ModuleSource& m : res.sources) {
    if (m.fileName == "su1_sub.xlsx") { saved = &m; }
  }
  ASSERT_NE(saved, nullptr);
  EXPECT_EQ(saved->concatRows.size(), 2);
  EXPECT_EQ(saved->rows.at(0).checkNote,
            QString("점검해 보세요: assign L88 (en_test = reg[4])"));
  bool hasLogicWarn = false;
  for (const top::LintWarning& w : res.warnings) {
    if (w.message.contains("Top 로직 연결 - 원본 L88 확인")) {
      hasLogicWarn = true;
    }
  }
  EXPECT_TRUE(hasLogicWarn);
}

#endif
