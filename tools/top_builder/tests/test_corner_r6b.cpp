#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "io/EditedWorkbook.h"
#include "test_util.h"
#ifdef TOP_HAS_OPENXLSX_TEST
#include <OpenXLSX.hpp>
#endif

namespace {
[[maybe_unused]] QString r6Fixture(const char* dir) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + dir;
}
}  // namespace

TEST(TopCornerR6B, HostileEditFormulaKoreanSheetAndMergedKept) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = tmp.path() + "/case";
  QDir().mkpath(dir);
  ASSERT_TRUE(QFile::copy(r6Fixture("r6_edit") + "/su1_r6m.xlsx",
                          dir + "/su1_r6m.xlsx"));
  const top::BuildResult before = top::buildFromFolder(dir, "top");
  ASSERT_EQ(before.sources.size(), 1);
  ASSERT_EQ(before.sources.at(0).rows.size(), 3);
  EXPECT_TRUE(testutil::hasErrorAtRow(before.errors, 4, "비어"));
  top::FileRowEdits edits;
  edits.insert(4, top::RowEdit{"=CMD|' /C calc'!A0", "=1+1",
                               QString(), QString()});
  QString bak, err;
  ASSERT_TRUE(top::saveEditedWorkbook(dir + "/su1_r6m.xlsx",
              dir + "/su1_r6m.xlsx", edits, true, bak, err))
      << err.toStdString();
  OpenXLSX::XLDocument doc;
  doc.open((dir + "/su1_r6m.xlsx").toUtf8().toStdString());
  const std::string ports = QStringLiteral("Ports_편집").toStdString();
  const std::string memoName = QStringLiteral("메모").toStdString();
  auto ws = doc.workbook().worksheet(ports);
  auto d4 = ws.cell(OpenXLSX::XLCellReference("D4"));
  auto e4 = ws.cell(OpenXLSX::XLCellReference("E4"));
  EXPECT_EQ(d4.value().type(), OpenXLSX::XLValueType::String);
  EXPECT_FALSE(d4.hasFormula());
  EXPECT_FALSE(e4.hasFormula());
  EXPECT_EQ(d4.value().get<std::string>(), "=CMD|' /C calc'!A0");
  auto memo = doc.workbook().worksheet(memoName);
  auto a1 = memo.cell(OpenXLSX::XLCellReference("A1"));
  auto a2 = memo.cell(OpenXLSX::XLCellReference("A2"));
  auto a4 = memo.cell(OpenXLSX::XLCellReference("A4"));
  EXPECT_EQ(a1.value().get<std::string>(), "메모 시트 보존");
  EXPECT_TRUE(a2.hasFormula());
  EXPECT_EQ(a4.value().get<std::string>(), "병합-보존");
  doc.close();
  const top::BuildResult after = top::buildFromFolder(dir, "top");
  EXPECT_FALSE(after.ok);
  EXPECT_TRUE(after.code.isEmpty());
  EXPECT_TRUE(testutil::hasErrorAtRow(after.errors, 4, "올바른 Verilog"));
#endif
}
