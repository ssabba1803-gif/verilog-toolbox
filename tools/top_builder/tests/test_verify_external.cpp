#include <gtest/gtest.h>
#include <QString>
#include "verify/Verify.h"
#include "verify_l2_fixture.h"

namespace {
using top::verify::Status;
using top::verify::VerifyResult;
}  // namespace

TEST(VerifyExternal, DetectTopModuleNameIgnoresComments) {
  const QString code =
      "// Top module: not_this\n// module also_comment\n"
      "module real_top (\n  input a\n);\nendmodule\n";
  EXPECT_EQ(top::verify::detectTopModuleName(code), QString("real_top"));
  EXPECT_EQ(top::verify::detectTopModuleName("no module here"),
            QString());
}

TEST(VerifyExternal, GeneratedCodeDetectsTopName) {
  const top::BuildResult b = vtest::l2Fixture();
  EXPECT_EQ(top::verify::detectTopModuleName(b.code), QString("top_v"));
}

TEST(VerifyExternal, CleanExternalTopPassesL1) {
  const top::BuildResult b = vtest::l2Fixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const VerifyResult v =
      top::verify::verifyExternalTop("top_v", b, b.code);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v);
  EXPECT_EQ(v.failCount, 0);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "aa"));
}

TEST(VerifyExternal, MutatedExternalTopFailsL1) {
  const top::BuildResult b = vtest::l2Fixture();
  const QString code = vtest::replaceOnce(
      b.code, ".mode (4'hF)", ".mode (4'h0)");
  const VerifyResult v =
      top::verify::verifyExternalTop("top_v", b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Const, "mode"))
      << vtest::dumpRows(v);
}

TEST(VerifyExternal, WrongSliceMutationFailsL1) {
  const top::BuildResult b = vtest::l2Fixture();
  const QString code = vtest::replaceOnce(
      b.code, ".hi (bus[7:4])", ".hi (bus[3:0])");
  const VerifyResult v =
      top::verify::verifyExternalTop("top_v", b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Bit, "hi"))
      << vtest::dumpRows(v);
}
