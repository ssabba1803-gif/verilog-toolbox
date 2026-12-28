#include <gtest/gtest.h>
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
  EXPECT_TRUE(res.code.contains(
      "  assign su1_leaf_aa_cat[15:8] = bb[7:0];\n"))
      << res.code.toStdString();
  EXPECT_TRUE(res.code.contains(
      "  assign su1_leaf_aa_cat[7:4]  = cc[3:0];\n"));
  EXPECT_TRUE(res.code.contains(
      "  assign su1_leaf_aa_cat[3:0]  = dd[3:0];\n"));
  EXPECT_TRUE(res.code.contains("    .aa (su1_leaf_aa_cat),\n"));
  EXPECT_TRUE(res.code.contains("    .en (en_test),\n"));
  EXPECT_TRUE(res.code.contains("    .y (y_out)\n"));
  // 원본 top: src u_src (.clk(clk), .bb(bb), .cc(cc), .dd(dd))
  EXPECT_TRUE(res.code.contains("    .clk (clk),\n"));
  EXPECT_TRUE(res.code.contains("    .bb (bb),\n"));
  EXPECT_TRUE(res.code.contains("    .cc (cc),\n"));
  EXPECT_TRUE(res.code.contains("    .dd (dd)\n"));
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
