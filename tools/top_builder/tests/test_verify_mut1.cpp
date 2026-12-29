#include <gtest/gtest.h>
#include <QString>
#include "verify_fixture.h"

namespace {
using top::verify::Status;
using top::verify::VerifyResult;
}  // namespace

TEST(VerifyMutation, MissingConnectionIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(b.code, ".d (din)", ".d (/*NC*/)");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Missing, "d"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Missing, "d"), 8);
}

TEST(VerifyMutation, WrongSliceBitNumberIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(
      b.code, ".hi (bus[7:4])", ".hi (bus[3:0])");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Bit, "hi"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Bit, "hi"), 4);
}

TEST(VerifyMutation, WrongNetIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(
      b.code, ".q (dout)", ".q (din)");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Net, "q"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Net, "q"), 8);
  EXPECT_EQ(vtest::rowBits(v, Status::Multi, "din"), 8);
}

TEST(VerifyMutation, WrongConstIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(
      b.code, ".mode (4'hF)", ".mode (4'h0)");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Const, "mode"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Const, "mode"), 4);
}

TEST(VerifyMutation, ConnectionWidthMismatchIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(
      b.code, ".d (din)", ".d (din[3:0])");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Width, "d"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Width, "d"), 8);
}
