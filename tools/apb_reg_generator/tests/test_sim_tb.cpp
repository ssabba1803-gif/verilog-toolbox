#include <gtest/gtest.h>
#include <atomic>
#include "sim/SimRunner.h"
#include "sim/SimTbGenerator.h"
#include "test_util.h"

TEST(SimTb, BuildsSelfCheckingStructureForBaseDoc) {
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "apb_reg_map");
  ASSERT_TRUE(result.ok());
  const QString tb =
      apb::sim::buildBitTestbench(result.design, "apb_reg_map");
  EXPECT_TRUE(tb.contains("module apb_reg_map_tb;"));
  EXPECT_TRUE(tb.contains("apb_reg_map dut ("));
  EXPECT_TRUE(tb.contains(".cfgA(cfgA)"));
  EXPECT_TRUE(tb.contains(".PSTRB(PSTRB)"));
  EXPECT_TRUE(tb.contains("reg [15:8] cfgA;"));
  EXPECT_TRUE(tb.contains("cfgA = 0;"));
  EXPECT_TRUE(tb.contains("task apb_write;"));
  EXPECT_TRUE(tb.contains("task apb_read;"));
  EXPECT_TRUE(tb.contains("task expect_word;"));
  EXPECT_TRUE(tb.contains("APB_SIM_RESULT checks=%0d errors=%0d"));
  EXPECT_TRUE(tb.contains("APB_SIM_PASS"));
  EXPECT_TRUE(tb.contains("APB_SIM_TIMEOUT"));
  EXPECT_TRUE(tb.contains("expect_word(9'h000, 32'h00000000);"));
  EXPECT_TRUE(tb.contains("apb_write(9'h000, 32'h00000001, 4'b0001);"));
  EXPECT_TRUE(tb.contains("apb_write(9'h000, 32'h000000FE, 4'b0001);"));
  EXPECT_TRUE(tb.contains("apb_write(9'h000, 32'hFFFFFFFF, 4'b0000);"));
  EXPECT_TRUE(tb.contains("apb_write(9'h000, 32'hFFFFFFFF, 4'b1111);"));
  EXPECT_TRUE(tb.contains("Read Only / input bit protection"));
}

TEST(SimTools, MissingToolsMessageAndResult) {
  const QString msg = apb::sim::missingToolsMessage();
  EXPECT_TRUE(msg.contains("Icarus Verilog(iverilog/vvp)"));
  EXPECT_TRUE(msg.contains("OSS CAD Suite"));
  const apb::sim::SimRunResult missing = apb::sim::missingToolsResult();
  EXPECT_FALSE(missing.ran);
  EXPECT_FALSE(missing.pass);
  EXPECT_EQ(missing.log, msg);
  EXPECT_FALSE(missing.title.isEmpty());
}

TEST(SimTools, LocateReturnsEitherBothPathsOrNotOk) {
  const apb::sim::SimTools tools = apb::sim::locateSimTools();
  if (!tools.ok) {
    EXPECT_TRUE(tools.iverilog.isEmpty() || tools.vvp.isEmpty());
    return;
  }
  EXPECT_TRUE(tools.iverilog.contains("iverilog"));
  EXPECT_TRUE(tools.vvp.contains("vvp"));
}

TEST(SimRunner, LocalSimulationPassesWhenToolsInstalled) {
  const apb::sim::SimTools tools = apb::sim::locateSimTools();
  if (!tools.ok) {
    GTEST_SKIP() << "iverilog/vvp 없음 — 미설치 분기는 별도 테스트";
  }
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "apb_reg_map");
  ASSERT_TRUE(result.ok());
  const apb::sim::SimRunResult res =
      apb::sim::runLocalSimulation(result.design, "apb_reg_map", 60000);
  EXPECT_TRUE(res.ran);
  EXPECT_TRUE(res.pass) << res.log.toStdString();
  EXPECT_GT(res.checks, 30);
  EXPECT_EQ(res.errors, 0);
}

TEST(SimRunner, CancelledSimulationReturnsCancelledWithoutPass) {
  const apb::sim::SimTools tools = apb::sim::locateSimTools();
  if (!tools.ok) {
    GTEST_SKIP() << "iverilog/vvp 없음 — 취소 테스트 생략";
  }
  apb::MapDocument doc = testutil::baseDoc();
  const apb::ValidationResult result = testutil::validate(doc, "apb_reg_map");
  ASSERT_TRUE(result.ok());
  std::atomic<bool> cancel{true};
  const apb::sim::SimRunResult res = apb::sim::runLocalSimulation(
      result.design, "apb_reg_map", 60000, &cancel);
  EXPECT_TRUE(res.ran);
  EXPECT_TRUE(res.cancelled);
  EXPECT_FALSE(res.pass);
  EXPECT_TRUE(res.title.contains("중단"));
}
