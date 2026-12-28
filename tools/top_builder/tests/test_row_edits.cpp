#include <gtest/gtest.h>
#include "builder/RowEditApply.h"
#include "builder/TopBuilder.h"
#include "validator/ConnectionCheck.h"

namespace {
[[maybe_unused]] QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}

[[maybe_unused]] top::RowEditMap editsOf(const QString& n3, const QString& t3,
                        const QString& n4, const QString& t4) {
  top::FileRowEdits rows;
  rows.insert(4, top::RowEdit{n3, t3, QString(), QString()});
  rows.insert(5, top::RowEdit{n4, t4, QString(), QString()});
  top::RowEditMap m;
  m.insert("su1_edit.xlsx", rows);
  return m;
}
}  // namespace

TEST(ConnCheck, UnconnectedRowsAndEmptyFix) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult bad = top::buildFromFolder(fixture("check"), "top");
  EXPECT_FALSE(bad.ok);
  const top::ConnectionSummary sum = top::checkConnections(bad);
    ASSERT_EQ(sum.unconnected, 2);
  EXPECT_EQ(sum.errors, 0);
  ASSERT_EQ(sum.issues.size(), 2);
  EXPECT_TRUE(sum.issues.at(0).unconnected);
  EXPECT_EQ(sum.issues.at(0).row, 4);
  EXPECT_TRUE(sum.issues.at(0).causes.join(" ").contains("비어"));
  EXPECT_TRUE(sum.issues.at(0).badges.join(" ")
                  .contains("[Excel 파일 수정]"));
  const top::RowEditMap edits = editsOf("dout", "output", "din2", "input");
  const top::BuildResult ok =
      top::buildFromFolder(fixture("check"), "top", {}, edits);
  ASSERT_TRUE(ok.ok) << ok.errors.first().toText().toStdString();
  EXPECT_TRUE(ok.code.contains("dout"));
  EXPECT_TRUE(ok.code.contains("din2"));
  EXPECT_TRUE(top::checkConnections(ok).issues.isEmpty());
  EXPECT_TRUE(ok.sources.at(0).rows.at(2).edited);
#endif
}

TEST(ConnCheck, InvalidEditRevalidatesAsError) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::RowEditMap edits = editsOf("dout", "wire", "din2", "input");
  const top::BuildResult res =
      top::buildFromFolder(fixture("check"), "top", {}, edits);
  EXPECT_FALSE(res.ok);
  const top::ConnectionSummary sum = top::checkConnections(res);
  EXPECT_EQ(sum.unconnected, 0);
  ASSERT_EQ(sum.errors, 1);
  EXPECT_FALSE(sum.issues.at(0).unconnected);
  EXPECT_EQ(sum.issues.at(0).row, 4);
  EXPECT_TRUE(sum.issues.at(0).causes.join(" ").contains("로드"));
  EXPECT_TRUE(sum.issues.at(0).edited);
  EXPECT_TRUE(sum.issues.at(0).badges.join(" ")
                  .contains("[Excel 파일 수정]"));
#endif
}
