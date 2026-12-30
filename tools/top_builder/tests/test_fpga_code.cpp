#include <gtest/gtest.h>
#include "fpga_util.h"

using testutil::hasCode;

TEST(FpgaCode, FourStatesAndResetReplication) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const top::BuildResult res =
      fpgatest::build(tmp, fpgatest::header(), fpgatest::baseRows());
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok) << res.code.toStdString();
  const QString& c = res.code;
  // 1) clk|clk: 같은 넷은 조건 분기 없이 1줄.
  EXPECT_TRUE(hasCode(c, ".clk (clk)")) << c.toStdString();
  EXPECT_TRUE(hasCode(c, "input  [7:0] y_out") ||
              hasCode(c, "output [7:0] y_out"));
  // 2) rstn|rstn1 · PRESETn|PRESETn2: ifdef/else + 1-FF 복제 블록.
  EXPECT_TRUE(c.contains("`ifdef USE_FPGA"));
  EXPECT_TRUE(hasCode(c, ".rstn (rstn1)"));
  EXPECT_TRUE(hasCode(c, ".rstn (rstn)"));
  EXPECT_TRUE(hasCode(c, ".PRESETn (PRESETn2)"));
  EXPECT_TRUE(c.contains("(* dont_touch = \"true\" *) reg rstn1;"));
  EXPECT_TRUE(c.contains("(* dont_touch = \"true\" *) reg rstn4;"));
  EXPECT_TRUE(c.contains("(* dont_touch = \"true\" *) reg PRESETn1;"));
  EXPECT_TRUE(c.contains("always @(posedge clk or negedge rstn)"));
  EXPECT_TRUE(c.contains("always @(posedge clk or negedge PRESETn)"));
  // 해제 분기는 상수 1'b1이 아니라 각 base(rstn/PRESETn)를 대입한다.
  EXPECT_TRUE(c.contains("rstn1 <= rstn;")) << c.toStdString();
  EXPECT_TRUE(c.contains("rstn4 <= rstn;")) << c.toStdString();
  EXPECT_TRUE(c.contains("PRESETn1 <= PRESETn;")) << c.toStdString();
  EXPECT_TRUE(c.contains("PRESETn4 <= PRESETn;")) << c.toStdString();
  EXPECT_FALSE(c.contains("rstn1 <= 1'b1;"));
  EXPECT_FALSE(c.contains("rstn4 <= 1'b1;"));
  EXPECT_FALSE(c.contains("PRESETn1 <= 1'b1;"));
  EXPECT_FALSE(c.contains("PRESETn4 <= 1'b1;"));
  // 3) MS_ctrl|NO_PORT: 포트 선언과 연결이 `ifndef USE_FPGA로 생략.
  EXPECT_TRUE(c.contains("`ifndef USE_FPGA"));
  EXPECT_TRUE(hasCode(c, ", input  [7:0] MS_ctrl") ||
              hasCode(c, ", input  MS_ctrl"));
  EXPECT_TRUE(hasCode(c, ".MS_ctrl (MS_ctrl)"));
  // 4) dbg_out|NC: 포트는 있고 연결은 .port(/*NC*/).
  EXPECT_TRUE(hasCode(c, ".dbg_out (/*NC*/)"));
  EXPECT_FALSE(c.contains(".dbg_out ()"));
  // 정렬 + 방향 주석 "// 출발 -> 받는곳".
  EXPECT_TRUE(c.contains("// TOP -> su1_cam")) << c.toStdString();
  EXPECT_TRUE(c.contains("// su1_cam -> TOP")) << c.toStdString();
  EXPECT_TRUE(c.contains("// NC")) << c.toStdString();
#endif
}

TEST(FpgaCode, BlankMacroCellIsRejected) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  QVector<QStringList> rows = {
      {"input", "1", "clk", "clk", "input", ""},
      {"output", "1", "y", "y_out", "output", "y_out"}};
  const top::BuildResult res =
      fpgatest::build(tmp, fpgatest::header(), rows);
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(res.errors, "비어 있습니다"));
  EXPECT_TRUE(testutil::hasErrorContaining(res.errors, "USE_FPGA"));
#endif
}

TEST(FpgaCode, UnknownMacroColumnIsSupportedAndFlagged) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QStringList hdr = fpgatest::header({"USE_DDR"});
  QVector<QStringList> rows = fpgatest::baseRows();
  const QStringList same = {"clk", "rstn", "PRESETn", "MS_ctrl",
                            "y_out", "NC"};
  for (int i = 0; i < rows.size(); ++i) { rows[i] << same.at(i); }
  const top::BuildResult res = fpgatest::build(tmp, hdr, rows);
  for (const top::SourceError& e : res.errors) {
    ADD_FAILURE() << e.toText().toStdString();
  }
  ASSERT_TRUE(res.ok);
  bool warned = false;
  for (const top::LintWarning& w : res.warnings) {
    if (w.message.contains("USE_DDR")) { warned = true; }
  }
  EXPECT_TRUE(warned);
  EXPECT_FALSE(res.code.contains("ifdef USE_DDR"));
#endif
}

TEST(FpgaCode, InvalidResetRegNameIsRejected) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  QVector<QStringList> rows = {
      {"input", "1", "clk", "clk", "input", "clk"},
      {"input", "1", "rstn", "rstn", "input", "rstn9"},
      {"output", "8", "y", "y_out", "output", "y_out"}};
  const top::BuildResult res =
      fpgatest::build(tmp, fpgatest::header(), rows);
  EXPECT_FALSE(res.ok);
  EXPECT_TRUE(testutil::hasErrorContaining(res.errors, "rstn9"));
#endif
}
