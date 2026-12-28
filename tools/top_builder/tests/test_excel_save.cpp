#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "io/EditedWorkbook.h"
#include "validator/ConnectionCheck.h"
#ifdef TOP_HAS_OPENXLSX_TEST
#include <OpenXLSX.hpp>
#endif

namespace {
[[maybe_unused]] QString fixtureFile() {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/check/su1_edit.xlsx";
}
[[maybe_unused]] QString copyCheckDir(const QString& base) {
  QDir().mkpath(base);
  QFile::copy(fixtureFile(), base + "/su1_edit.xlsx");
  return base;
}
[[maybe_unused]] top::FileRowEdits fixRow3() {
  top::FileRowEdits e;
  e.insert(4, top::RowEdit{"dout", "output", QString(), QString()});
  return e;
}
}  // namespace

TEST(ExcelSave, WritesEditedCellsBackupAndPreservesSheet) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = copyCheckDir(tmp.path() + "/case");
  const QString src = dir + "/su1_edit.xlsx";
  QString backup, err;
  ASSERT_TRUE(top::saveEditedWorkbook(src, src, fixRow3(), true, backup, err))
      << err.toStdString();
  EXPECT_EQ(backup, src + ".bak");
  EXPECT_TRUE(QFileInfo::exists(backup));
  const top::BuildResult res = top::buildFromFolder(dir, "top");
  const top::ConnectionSummary sum = top::checkConnections(res);
  EXPECT_EQ(sum.unconnected, 1);
  const top::InputRow& r3 = res.sources.at(0).rows.at(2);
  EXPECT_EQ(r3.topNet, QString("dout"));
  EXPECT_EQ(r3.topType, QString("output"));
  EXPECT_EQ(res.sources.at(0).rows.at(3).topNet, QString());
  OpenXLSX::XLDocument doc;
  doc.open(src.toUtf8().toStdString());
  auto wb = doc.workbook();
  EXPECT_GE(wb.worksheetNames().size(), 2u);
  auto notes = wb.worksheet("Notes");
  const std::string val =
      notes.cell(OpenXLSX::XLCellReference("A2")).value().get<std::string>();
  EXPECT_EQ(QString::fromStdString(val), QString("keep-me"));
  doc.close();
  const QString bakDir = tmp.path() + "/bakcase";
  QDir().mkpath(bakDir);
  ASSERT_TRUE(QFile::copy(backup, bakDir + "/su1_edit.xlsx"));
  const top::BuildResult old = top::buildFromFolder(bakDir, "top");
  EXPECT_EQ(top::checkConnections(old).unconnected, 2);
#endif
}

TEST(ExcelSave, SavesCopyWithAnotherNameWithoutTouchingSource) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = copyCheckDir(tmp.path() + "/case");
  const QString src = dir + "/su1_edit.xlsx";
  const QString outDir = tmp.path() + "/out";
  QDir().mkpath(outDir);
  const QString dst = outDir + "/copy_edit.xlsx";
  QString backup, err;
  ASSERT_TRUE(top::saveEditedWorkbook(src, dst, fixRow3(), false, backup,
                                      err)) << err.toStdString();
  EXPECT_TRUE(backup.isEmpty());
  EXPECT_TRUE(QFileInfo::exists(dst));
  const top::BuildResult old = top::buildFromFolder(dir, "top");
  EXPECT_EQ(top::checkConnections(old).unconnected, 2);
  const QString checkDir = tmp.path() + "/fromcopy";
  QDir().mkpath(checkDir);
  ASSERT_TRUE(QFile::copy(dst, checkDir + "/su1_edit.xlsx"));
  const top::BuildResult fixed = top::buildFromFolder(checkDir, "top");
  EXPECT_EQ(top::checkConnections(fixed).unconnected, 1);
  EXPECT_EQ(fixed.sources.at(0).rows.at(2).topNet, QString("dout"));
#endif
}
