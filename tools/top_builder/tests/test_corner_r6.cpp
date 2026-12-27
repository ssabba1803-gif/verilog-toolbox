#include <gtest/gtest.h>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "io/EditedWorkbook.h"
#include "inst_util.h"
#include "test_util.h"
#include "validator/ConnectionCheck.h"
#include "validator/NetValidator.h"
namespace {
top::InputRow checked(const top::InputRow& in,
                      QVector<top::SourceError>& errors) {
  top::InputRow row = in;
  top::validateRow(row, "su1_m.xlsx", errors);
  return row;
}
}
TEST(SliceCornerR6, SingleBitSelfRangeIrq3131) {
  QVector<top::SourceError> errors;
  const top::InputRow hi = checked(
      testutil::makeRow(2, "input", "1", "irq", "irq[31:31]", "wire"),
      errors);
  EXPECT_TRUE(hi.valid);
  EXPECT_TRUE(hi.sliced);
  EXPECT_EQ(hi.sliceHi, 31);
  EXPECT_EQ(hi.sliceLo, 31);
  EXPECT_TRUE(errors.isEmpty());
  const top::InputRow huge = checked(
      testutil::makeRow(4, "input", "1", "irq", "irq[65536:65536]", "wire"),
      errors);
  EXPECT_FALSE(huge.valid);
  QVector<top::SourceError> netErr;
  const top::ModuleSource drv = testutil::makeModule(1, "m", {
      testutil::makeRow(2, "output", "32", "irq", "irq[31:0]", "wire")},
      netErr);
  const top::ModuleSource ld = testutil::makeModule(2, "n", {
      testutil::makeRow(2, "input", "31", "irq", "irq[30:0]", "wire"),
      testutil::makeRow(3, "input", "1", "top_bit", "irq[31:31]", "wire")},
      netErr);
  top::validateNets({drv, ld}, netErr);
  ASSERT_TRUE(netErr.isEmpty()) << netErr.first().toText().toStdString();
  QVector<top::SourceError> badErr;
  const top::ModuleSource bad = testutil::makeModule(3, "p", {
      testutil::makeRow(2, "input", "2", "irq", "irq[31:31]", "wire")},
      badErr);
  top::validateNets({drv, bad}, badErr);
  EXPECT_TRUE(testutil::hasErrorContaining(badErr, "불일치"));
}
TEST(TopCornerR6, MultiInstanceBypassInlineEditSaveRepeat) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString dir = tmp.path() + "/case";
  QDir().mkpath(dir);
  const QString src = QString::fromUtf8(TOP_FIXTURE_DIR) +
                      "/check/su1_edit.xlsx";
  ASSERT_TRUE(QFile::copy(src, dir + "/su1_edit.xlsx"));
  top::InstanceOptions opt{.count = 2, .autoNumber = true, .bypass = true};
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su1_edit.xlsx", opt);
  top::RowEditMap edits;
  top::FileRowEdits rows;
  rows.insert(4, top::RowEdit{"dout", "output", QString(), QString()});
  rows.insert(5, top::RowEdit{"din2", "input", QString(), QString()});
  edits.insert("su1_edit.xlsx", rows);
  const top::BuildResult r1 = top::buildFromFolder(dir, "top", opts, edits);
  ASSERT_TRUE(r1.ok) << r1.errors.first().toText().toStdString();
  EXPECT_TRUE(r1.code.contains("edit_bypass su1_edit_0"));
  EXPECT_TRUE(r1.code.contains("edit_bypass su1_edit_1"));
  QString bak, err;
  ASSERT_TRUE(top::saveEditedWorkbook(dir + "/su1_edit.xlsx",
              dir + "/su1_edit.xlsx", rows, true, bak, err))
      << err.toStdString();
  const top::BuildResult r2 = top::buildFromFolder(dir, "top", opts);
  ASSERT_TRUE(r2.ok) << r2.errors.first().toText().toStdString();
  EXPECT_EQ(top::checkConnections(r2).issues.size(), 0);
  top::FileRowEdits rows2;
  rows2.insert(4, top::RowEdit{"dout3", "output", QString(), QString()});
  top::RowEditMap edits2;
  edits2.insert("su1_edit.xlsx", rows2);
  ASSERT_TRUE(top::saveEditedWorkbook(dir + "/su1_edit.xlsx",
              dir + "/su1_edit.xlsx", rows2, true, bak, err))
      << err.toStdString();
  const top::BuildResult r3 = top::buildFromFolder(dir, "top", opts);
  ASSERT_TRUE(r3.ok) << r3.errors.first().toText().toStdString();
  EXPECT_TRUE(r3.code.contains("dout3_0"));
#endif
}
