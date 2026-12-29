#include <gtest/gtest.h>
#include <QString>
#include "builder/TopBuilder.h"
#include "verify/L2Verify.h"
#include "verify_l2_fixture.h"

TEST(L2Sim, CleanRoundTripFixturePasses) {
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (!tools.ok) { GTEST_SKIP() << "iverilog/vvp 없음 — 미설치 분기 별도 검증"; }
  const top::BuildResult b = vtest::l2Fixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const top::verify::L2Result r =
      top::verify::runL2Verify("top_v", b, b.code, 30000);
  EXPECT_TRUE(r.ran);
  EXPECT_TRUE(r.pass) << r.log.toStdString();
  EXPECT_EQ(r.passChecks, 108);
  EXPECT_EQ(r.failChecks, 0);
  EXPECT_EQ(r.constPass, 8);
  EXPECT_EQ(r.netPass, 100);
  EXPECT_EQ(r.skippedBits, 1);
  EXPECT_TRUE(r.statusText.contains("PASS"));
}

TEST(L2Sim, WorkbookConcatRoundTripPasses) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const toolbox::SimTools tools = toolbox::locateSimTools();
  if (!tools.ok) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) +
      "/concat_roundtrip";
  const top::BuildResult b = top::buildFromFolder(dir, "concat_top");
  ASSERT_TRUE(b.ok);
  const top::verify::L2Result r =
      top::verify::runL2Verify("concat_top", b, b.code, 30000);
  EXPECT_TRUE(r.ran);
  EXPECT_TRUE(r.pass) << r.log.toStdString();
  EXPECT_EQ(r.passChecks, 50);
  EXPECT_EQ(r.failChecks, 0);
  EXPECT_EQ(r.skippedBits, 1);
  const QString rep = top::verify::l2ReportText(r);
  EXPECT_TRUE(rep.contains("판정: PASS"));
#endif
}

TEST(L2Sim, UnresolvedParameterWidthSkipsSafely) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic";
  const top::BuildResult b = top::buildFromFolder(dir, "basic_top");
  ASSERT_TRUE(b.ok);
  const top::verify::L2Result r =
      top::verify::runL2Verify("basic_top", b, b.code, 30000);
  EXPECT_TRUE(r.emitted);
  EXPECT_TRUE(r.widthUnresolved);
  EXPECT_TRUE(r.skipped);
  EXPECT_FALSE(r.ran);
  EXPECT_EQ(r.statusText, QString("SKIP (unresolved width)"));
  EXPECT_FALSE(r.unresolvedNotes.isEmpty());
#endif
}
