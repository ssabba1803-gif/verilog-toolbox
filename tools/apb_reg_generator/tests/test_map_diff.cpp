#include <gtest/gtest.h>
#include "diff/MapDiff.h"
#include "test_util.h"

namespace {

const apb::DiffEntry* findEntry(const apb::MapDiffResult& r,
                                const QString& kind, const QString& name) {
  for (const apb::DiffEntry& e : r.entries) {
    if (e.kind == kind && e.name == name) { return &e; }
  }
  return nullptr;
}

QString fixture(const QString& name) {
  return QStringLiteral(APB_FIXTURE_DIR "/") + name;
}

}  // namespace

TEST(MapDiff, SameMapHasNoChanges) {
  const QString path = fixture("diff_old.xlsx");
  const apb::MapDiffResult r = apb::MapDiff::compareFiles(path, path, "m");
  ASSERT_TRUE(r.ok) << r.error.toStdString();
  EXPECT_TRUE(r.entries.isEmpty());
  EXPECT_FALSE(r.summary.headerImpact);
}

TEST(MapDiff, MissingFileShowsExcelErrorBadge) {
  const apb::MapDiffResult r = apb::MapDiff::compareFiles(
      "/nonexistent/old.xlsx", "/nonexistent/new.xlsx", "m");
  EXPECT_FALSE(r.ok);
  EXPECT_TRUE(r.error.contains("[Excel 파일 수정]"));
  EXPECT_TRUE(r.error.contains("예전 맵"));
  EXPECT_TRUE(r.error.contains("해결:"));
}

TEST(MapDiff, EmptyPathsShowSettingsErrorBadge) {
  const apb::MapDiffResult r = apb::MapDiff::compareFiles("", "", "m");
  EXPECT_FALSE(r.ok);
  EXPECT_TRUE(r.error.contains("[설정 확인]"));
  EXPECT_TRUE(r.error.contains("해결:"));
}

TEST(MapDiff, DetectsAllChangeKindsAndHeaderImpact) {
  const apb::MapDiffResult r =
      apb::MapDiff::compareFiles(fixture("diff_old.xlsx"),
                                 fixture("diff_new.xlsx"), "my_regs");
  ASSERT_TRUE(r.ok) << r.error.toStdString();
  const apb::DiffEntry* acc = findEntry(r, "Access", "ctrl");
  ASSERT_NE(acc, nullptr);
  EXPECT_EQ(acc->kindLabel, QStringLiteral("속성 변경"));
  EXPECT_EQ(acc->before, QStringLiteral("RW"));
  EXPECT_EQ(acc->after, QStringLiteral("W1C"));
  EXPECT_TRUE(acc->headerImpact);
  const apb::DiffEntry* rst = findEntry(r, "Reset", "ctrl");
  ASSERT_NE(rst, nullptr);
  EXPECT_EQ(rst->kindLabel, QStringLiteral("리셋 변경"));
  EXPECT_EQ(rst->before, QStringLiteral("0x00"));
  EXPECT_EQ(rst->after, QStringLiteral("0x0F"));
  const apb::DiffEntry* moved = findEntry(r, "Moved", "stat");
  ASSERT_NE(moved, nullptr);
  EXPECT_EQ(moved->kindLabel, QStringLiteral("주소 이동"));
  EXPECT_TRUE(moved->before.contains("I2C 1"));
  EXPECT_TRUE(moved->after.contains("I2C 3"));
  const apb::DiffEntry* dir = findEntry(r, "Direction", "stat");
  ASSERT_NE(dir, nullptr);
  EXPECT_EQ(dir->kindLabel, QStringLiteral("방향 변경"));
  EXPECT_EQ(dir->before, QStringLiteral("input"));
  EXPECT_EQ(dir->after, QStringLiteral("output"));
  ASSERT_NE(findEntry(r, "Removed", "legacy"), nullptr);
  ASSERT_NE(findEntry(r, "Added", "fresh"), nullptr);
  EXPECT_GE(r.summary.added, 1);
  EXPECT_GE(r.summary.removed, 1);
  EXPECT_EQ(r.summary.moved, 1);
  EXPECT_EQ(r.summary.accessChanged, 1);
  EXPECT_EQ(r.summary.resetChanged, 1);
  EXPECT_EQ(r.summary.directionChanged, 1);
  EXPECT_TRUE(r.summary.headerImpact);
  EXPECT_FALSE(r.summary.headerDetails.isEmpty());
  EXPECT_GT(r.summary.headerChanged + r.summary.headerRemoved +
            r.summary.headerAdded, 0);
}
