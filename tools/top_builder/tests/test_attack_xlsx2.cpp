#include <gtest/gtest.h>
#include "builder/TopBuilder.h"
#include "test_util.h"

namespace {
[[maybe_unused]] QString fixture(const char* name) {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(AttackXlsxFiles, SameModuleMismatchBadNamesAndDuplicates) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult same =
      top::buildFromFolder(fixture("attack_samemod"), "top");
  EXPECT_FALSE(same.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(same.errors, "포트 목록이 다릅니다"));
  bool named = false;
  for (const top::SourceError& e : same.errors) {
    if (e.file == "su2_fifo.xlsx") { named = true; }
  }
  EXPECT_TRUE(named);
  const top::BuildResult kw =
      top::buildFromFolder(fixture("attack_kwmod"), "top");
  EXPECT_FALSE(kw.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(kw.errors, "키워드"));
  const top::BuildResult num =
      top::buildFromFolder(fixture("attack_nummod"), "top");
  EXPECT_FALSE(num.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(num.errors, "숫자로 시작"));
  const top::BuildResult dupIdx =
      top::buildFromFolder(fixture("attack_dupidx"), "top");
  EXPECT_FALSE(dupIdx.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(dupIdx.errors, "중복"));
  const top::BuildResult dupSig =
      top::buildFromFolder(fixture("attack_dupsig"), "top");
  EXPECT_FALSE(dupSig.ok);
  EXPECT_TRUE(testutil::hasErrorAtRow(dupSig.errors, 3, "중복"));
  const top::BuildResult netName =
      top::buildFromFolder(fixture("attack_netname"), "top");
  EXPECT_FALSE(netName.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(netName.errors, "인스턴스 이름"));
  const top::BuildResult topName =
      top::buildFromFolder(fixture("attack_topname"), "top");
  EXPECT_FALSE(topName.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(topName.errors, "Top 모듈명"));
#endif
}

TEST(AttackXlsxFiles, UnrecognizedAndUnreadableFiles) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult ok =
      top::buildFromFolder(fixture("attack_unrecog"), "top");
  EXPECT_TRUE(ok.ok) << ok.errors.first().toText().toStdString();
  EXPECT_EQ(ok.modules.size(), 1);
  EXPECT_EQ(ok.files.size(), 5);
  int ignored = 0;
  for (const top::FoundFile& f : ok.files) {
    if (!f.recognized) { ++ignored; }
  }
  EXPECT_EQ(ignored, 4);
  const top::BuildResult inl =
      top::buildFromFolder(fixture("attack_inline"), "top");
  EXPECT_FALSE(inl.ok);
  EXPECT_TRUE(
      testutil::hasErrorContaining(inl.errors, "Excel 파일을 열지 못했습니다"));
  const top::BuildResult bad =
      top::buildFromFolder(fixture("attack_corrupt"), "top");
  EXPECT_FALSE(bad.ok);
  EXPECT_TRUE(
      testutil::hasErrorContaining(bad.errors, "Excel 파일을 열지 못했습니다"));
  const top::BuildResult ws =
      top::buildFromFolder(fixture("attack_wsheet"), "top");
  EXPECT_FALSE(ws.ok);
  EXPECT_TRUE(
      testutil::hasErrorContaining(ws.errors, "Ports 시트를 찾을 수 없습니다"));
#endif
}
