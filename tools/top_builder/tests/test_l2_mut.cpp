#include <gtest/gtest.h>
#include <QString>
#include "verify/L2Verify.h"
#include "verify_l2_fixture.h"

namespace {

bool toolsReady() { return toolbox::locateSimTools().ok; }

top::verify::L2Result runMutated(const QString& from, const QString& to) {
  const top::BuildResult b = vtest::l2Fixture();
  const QString code = vtest::replaceOnce(b.code, from, to);
  return top::verify::runL2Verify("top_v", b, code, 30000);
}

}  // namespace

TEST(L2Mutation, SwappedSliceBitIsCaughtBySimulation) {
  if (!toolsReady()) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const top::verify::L2Result r =
      runMutated(".hi (bus[7:4])", ".hi (bus[3:0])");
  EXPECT_TRUE(r.ran);
  EXPECT_FALSE(r.pass);
  EXPECT_GT(r.failChecks, 0);
  EXPECT_GT(r.netFail, 0);
  EXPECT_TRUE(r.log.contains("L2_FAIL NET")) << r.log.toStdString();
}

TEST(L2Mutation, WrongConstIsCaughtBySimulation) {
  if (!toolsReady()) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const top::verify::L2Result r =
      runMutated(".mode (4'hF)", ".mode (4'h0)");
  EXPECT_TRUE(r.ran);
  EXPECT_FALSE(r.pass);
  EXPECT_EQ(r.constFail, 4);
  EXPECT_TRUE(r.log.contains("L2_FAIL CONST")) << r.log.toStdString();
}

TEST(L2Mutation, WrongNetIsCaughtBySimulation) {
  if (!toolsReady()) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const top::verify::L2Result r = runMutated(".d (din)", ".d (bb)");
  EXPECT_TRUE(r.ran);
  EXPECT_FALSE(r.pass);
  EXPECT_GT(r.failChecks, 0);
  EXPECT_TRUE(r.log.contains("L2_FAIL NET")) << r.log.toStdString();
}

TEST(L2Mutation, ConcatSliceRotationIsCaughtBySimulation) {
  if (!toolsReady()) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const top::verify::L2Result r = runMutated(
      "assign su1_leaf_aa_cat[15:8] = bb[7:0];",
      "assign su1_leaf_aa_cat[15:8] = {bb[6:0], bb[7]};");
  EXPECT_TRUE(r.ran);
  EXPECT_FALSE(r.pass);
  EXPECT_GT(r.failChecks, 0);
  EXPECT_TRUE(r.log.contains("L2_FAIL NET")) << r.log.toStdString();
}

TEST(L2Mutation, OutputConcatSliceIsCaughtBySimulation) {
  if (!toolsReady()) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const top::verify::L2Result r = runMutated(
      "assign q[3:0] = su3_clo_zz_cat[3:0];",
      "assign q[3:0] = su3_clo_zz_cat[7:4];");
  EXPECT_TRUE(r.ran);
  EXPECT_FALSE(r.pass);
  EXPECT_GT(r.failChecks, 0);
  EXPECT_TRUE(r.log.contains("L2_FAIL NET")) << r.log.toStdString();
}

TEST(L2Mutation, CleanFixtureHasZeroFailures) {
  if (!toolsReady()) { GTEST_SKIP() << "iverilog/vvp 없음"; }
  const top::BuildResult b = vtest::l2Fixture();
  const top::verify::L2Result r =
      top::verify::runL2Verify("top_v", b, b.code, 30000);
  EXPECT_TRUE(r.pass) << r.log.toStdString();
  EXPECT_EQ(r.failChecks, 0);
}
