#include <gtest/gtest.h>
#include <QHash>
#include <QString>
#include "verify/VerifyStub.h"
#include "verify_fixture.h"

namespace {
using top::verify::Status;
using top::verify::VerifyResult;
}  // namespace

TEST(VerifyMutation, ExtraPortConnectionIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(
      b.code, ".d (din) ,", ".d (din),\n    .xspare (en),");
  const QString stub =
      top::verify::buildVerifyStubs(b.modules, b.params).value("leaf");
  QHash<QString, QString> stubs;
  stubs.insert("leaf", vtest::replaceOnce(
      stub, "  input wire [7:0] d,",
      "  input wire [7:0] d,\n  input wire xspare,"));
  const VerifyResult v = vtest::verifyMutated(b, code, stubs);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Extra, "xspare"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Extra, "xspare"), 1);
}

TEST(VerifyMutation, PortDirectionMismatchIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString stub =
      top::verify::buildVerifyStubs(b.modules, b.params).value("leaf");
  QHash<QString, QString> stubs;
  stubs.insert("leaf", vtest::replaceOnce(
      stub, "  input wire [3:0] hi,", "  output wire [3:0] hi,"));
  const VerifyResult v = vtest::verifyMutated(b, b.code, stubs);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Dir, "hi"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Dir, "hi"), 4);
}

TEST(VerifyMutation, MultiDriverIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  const QString code = vtest::replaceOnce(
      b.code, ".q (dout)", ".q (bus)");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Multi, "bus"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Multi, "bus"), 8);
}

TEST(VerifyMutation, UndrivenNetIsCaught) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  QString code = vtest::replaceOnce(
      b.code, "  wire [7:0] bus", "  wire [7:0] bus ;\n  wire [7:0] free_net");
  code = vtest::replaceOnce(code, ".d (din)", ".d (free_net)");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Undriven, "free_net"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Undriven, "free_net"), 8);
}

TEST(VerifyMutation, ConcatBitSwapIsCaught) {
  const top::BuildResult b = vtest::concatFixture();
  ASSERT_TRUE(b.errors.isEmpty());
  QString code = vtest::replaceOnce(b.code,
      "assign su1_clf_aa_cat[15:12] = bb[7:4];",
      "assign su1_clf_aa_cat[15:12] = bb[3:0];");
  code = vtest::replaceOnce(code,
      "assign su1_clf_aa_cat[11:8]  = bb[3:0];",
      "assign su1_clf_aa_cat[11:8]  = bb[7:4];");
  const VerifyResult v = vtest::verifyMutated(b, code);
  EXPECT_FALSE(v.ok);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Bit, "aa"))
      << vtest::dumpRows(v);
  EXPECT_EQ(vtest::rowBits(v, Status::Bit, "aa"), 8);
  EXPECT_GE(vtest::count(v, Status::Bit), 1);
}
