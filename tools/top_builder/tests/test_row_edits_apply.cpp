#include <gtest/gtest.h>
#include "builder/RowEditApply.h"
#include "builder/TopBuilder.h"
#include "validator/ConnectionCheck.h"

namespace {
[[maybe_unused]] QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(ConnCheck, PartialEditKeepsOtherRows) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  top::FileRowEdits rows;
  rows.insert(4, top::RowEdit{"dout", "output", QString(), QString()});
  top::RowEditMap edits;
  edits.insert("su1_edit.xlsx", rows);
  const top::BuildResult res =
      top::buildFromFolder(fixture("check"), "top", {}, edits);
  const top::ConnectionSummary sum = top::checkConnections(res);
  ASSERT_EQ(sum.unconnected, 1);
  EXPECT_EQ(sum.issues.at(0).row, 5);
  EXPECT_EQ(res.sources.at(0).rows.at(0).topNet, QString("data_in"));
  EXPECT_EQ(res.sources.at(0).rows.at(2).topNet, QString("dout"));
#endif
}

TEST(ConnCheck, PruneNoopEditRemovesUnchangedRows) {
  top::RowEditMap m;
  top::FileRowEdits r;
  r.insert(4, top::RowEdit{"dout", "output", "dout", "output"});
  m.insert("su1_edit.xlsx", r);
  top::pruneNoopEdit(m, "su1_edit.xlsx", 4);
  EXPECT_TRUE(m.isEmpty());
  r.insert(4, top::RowEdit{"dout2", "output", "dout", "output"});
  m.insert("su1_edit.xlsx", r);
  top::pruneNoopEdit(m, "su1_edit.xlsx", 4);
  EXPECT_FALSE(m.isEmpty());
  EXPECT_TRUE(m.value("su1_edit.xlsx").contains(4));
}
