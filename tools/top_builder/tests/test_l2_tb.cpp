#include "verify/L2Internal.h"
#include <gtest/gtest.h>
#include <QString>
#include "verify/L2Verify.h"
#include "verify_l2_fixture.h"

TEST(L2Tb, GeneratesSelfCheckingTbWithStubOutputsAndSummary) {
  const top::BuildResult b = vtest::l2Fixture();
  ASSERT_TRUE(b.errors.isEmpty())
      << (b.errors.isEmpty() ? std::string()
                             : b.errors.first().toText().toStdString());
  const top::verify::L2Result r =
      top::verify::generateL2Tb("top_v", b, b.code);
  ASSERT_TRUE(r.emitted) << r.errorText.toStdString();
  EXPECT_FALSE(r.widthUnresolved);
  EXPECT_EQ(r.topModule, QString("top_v"));
  EXPECT_EQ(r.tbFileName, QString("tb_top_v_conn_check.v"));
  EXPECT_EQ(r.driverGroups, 50);
  EXPECT_TRUE(r.tbText.contains("module tb_top_v_conn_check;"));
  EXPECT_TRUE(r.tbText.contains("module leaf ("));
  EXPECT_TRUE(r.tbText.contains("output reg [7:0] q"));
  EXPECT_TRUE(r.tbText.contains("input wire [15:0] aa"));
  EXPECT_TRUE(r.tbText.contains("L2_CLASS CONST: PASS %0d FAIL %0d"));
  EXPECT_TRUE(r.tbText.contains("L2_CLASS NET: PASS %0d FAIL %0d"));
  EXPECT_TRUE(r.tbText.contains("L2_SUMMARY: PASS %0d FAIL %0d"));
  EXPECT_TRUE(r.tbText.contains("L2_FAIL CONST %0s exp=%b got=%b"));
  EXPECT_TRUE(r.tbText.contains("L2_FAIL NET %0s exp=%b got=%b"));
  EXPECT_TRUE(r.tbText.contains("dut.su2_src.bb = 8'd0;"));
  EXPECT_TRUE(r.tbText.contains("dut.su2_src.bb[0] = 1'b1;"));
  // 싱크 50개를 벡터 하나로 묶어 기대 벡터와 ===로 비교한다.
  EXPECT_TRUE(r.tbText.contains("reg [49:0] l2_vec;"));
  EXPECT_TRUE(r.tbText.contains("task sample_vec;"));
  EXPECT_TRUE(r.tbText.contains("task chk_vec;"));
  EXPECT_TRUE(r.tbText.contains("function [8*64-1:0] net_label;"));
  EXPECT_TRUE(r.tbText.contains("dut.su1_leaf.aa[8]"));
  EXPECT_TRUE(r.tbText.contains("0: net_label = \"su1_leaf.d[0]\";"));
  EXPECT_FALSE(r.tbText.contains("chk_net("));
  const QString expDin0 = QString("50'b") + QString(49, '0') + "1";
  EXPECT_TRUE(r.tbText.contains("chk_vec(" + expDin0 + ");"));
  EXPECT_TRUE(r.tbText.contains("chk_vec(50'b0);"));
  EXPECT_TRUE(r.tbText.contains(
      "chk_const(dut.su1_leaf.mode[0], 1'b1, \"su1_leaf.mode[0]\");"));
  EXPECT_TRUE(r.tbText.contains(
      "chk_const(dut.su1_leaf.aa[1], 1'b1, \"su1_leaf.aa[1]\");"));
  EXPECT_TRUE(r.tbText.contains(
      "chk_const(dut.su1_leaf.aa[0], 1'b0, \"su1_leaf.aa[0]\");"));
  EXPECT_EQ(r.skippedBits, 1);
}

TEST(L2Run, MissingSimulatorReportsSkipAndStillEmitsTb) {
  const top::BuildResult b = vtest::l2Fixture();
  ASSERT_TRUE(b.errors.isEmpty());
  toolbox::SimTools missing;
  const top::verify::L2Result r = top::verify::runL2VerifyWithTools(
      "top_v", b, b.code, missing, 10000);
  EXPECT_TRUE(r.emitted);
  EXPECT_TRUE(r.skipped);
  EXPECT_FALSE(r.ran);
  EXPECT_FALSE(r.pass);
  EXPECT_EQ(r.statusText, QString("SKIP (simulator not installed)"));
  EXPECT_TRUE(r.log.contains("Icarus Verilog"));
  EXPECT_TRUE(r.tbText.contains("L2_SUMMARY"));
}

TEST(L2Run, ZeroCheckSummaryIsFail) {
  top::verify::L2Result r;
  top::verify::l2detail::parseRunLog(
      QStringLiteral("L2_SUMMARY: PASS 0 FAIL 0\nL2_RESULT: PASS\n"), r);
  EXPECT_FALSE(r.pass);
  EXPECT_TRUE(r.statusText.contains(QStringLiteral("FAIL")));
  top::verify::L2Result r2;
  top::verify::l2detail::parseRunLog(
      QStringLiteral("L2_SUMMARY: PASS 4 FAIL 0\nL2_RESULT: PASS\n"), r2);
  EXPECT_TRUE(r2.pass);
}
