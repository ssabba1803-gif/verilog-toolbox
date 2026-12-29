#include <gtest/gtest.h>
#include "test_util.h"
#include <QString>
#include "builder/TopBuilder.h"

namespace {
[[maybe_unused]] QString fixtureDir() {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/concat_roundtrip";
}
}  // namespace

TEST(ConcatRoundTrip, PortExtractorExcelBuildsEquivalentTop) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const top::BuildResult res = top::buildFromFolder(fixtureDir(), "concat_top");
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok);
  // 원본 top: leaf u_sub (.aa({bb,cc,dd}), .en(en_test), .y(y_out))
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign su1_leaf_aa_cat[15:8] = bb[7:0];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign su1_leaf_aa_cat[7:4]  = cc[3:0];\n"));
  EXPECT_TRUE(testutil::hasCode(res.code, 
      "  assign su1_leaf_aa_cat[3:0]  = dd[3:0];\n"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .aa (su1_leaf_aa_cat),"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .en (en_test),"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .y (y_out)"));
  // 원본 top: src u_src (.clk(clk), .bb(bb), .cc(cc), .dd(dd))
  EXPECT_TRUE(testutil::hasCode(res.code, "    .clk (clk),"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .bb (bb),"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .cc (cc),"));
  EXPECT_TRUE(testutil::hasCode(res.code, "    .dd (dd)"));
  // 원본 top: assign en_test = regb[4] → L11 비차단 경고로 전달
  bool warned = false;
  for (const top::LintWarning& w : res.warnings) {
    if (w.message.contains("Top 로직 연결 - 원본 L11 확인")) {
      warned = true;
    }
  }
  EXPECT_TRUE(warned);
#endif
}
