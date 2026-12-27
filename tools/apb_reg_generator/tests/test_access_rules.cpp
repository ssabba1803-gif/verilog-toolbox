#include <gtest/gtest.h>
#include "generator/CHeaderGenerator.h"
#include "generator/SpecDocGenerator.h"
#include "generator/VerilogGenerator.h"
#include "test_util.h"

namespace {

apb::MapDocument accessDoc() {
  apb::MapDocument doc;
  doc.loaded = true;
  apb::AddressRow w1c = testutil::makeRow(0, "[7:0] stat", "15", "X");
  w1c.accessText = "w1c";
  w1c.resetText = "0x0F";
  apb::AddressRow rc = testutil::makeRow(1, "[7:0] evt", "0", "X");
  rc.accessText = "RC";
  rc.resetText = "8'hA5";
  apb::AddressRow rw = testutil::makeRow(2, "[7:0] ctrl", "0", "X");
  rw.accessText = "RW";
  rw.resetText = "90";
  doc.rows.append(w1c);
  doc.rows.append(rc);
  doc.rows.append(rw);
  return doc;
}

}  // namespace

TEST(AccessRules, ParsesAccessAndResetAndOverridesInitial) {
  apb::MapDocument doc = accessDoc();
  const apb::ValidationResult res = testutil::validate(doc, "apb_reg_map");
  ASSERT_TRUE(res.ok()) << res.errors.first().toText().toStdString();
  EXPECT_EQ(res.design.bytes[0].initial, 0x0F);
  EXPECT_EQ(res.design.bytes[0].bits[0].access, apb::Access::W1C);
  EXPECT_EQ(res.design.bytes[1].initial, 0xA5);
  EXPECT_EQ(res.design.bytes[1].bits[0].access, apb::Access::RC);
  EXPECT_TRUE(res.design.bytes[1].bits[0].readOnly);
  EXPECT_EQ(res.design.bytes[2].initial, 90);
  EXPECT_EQ(res.design.bytes[2].bits[0].access, apb::Access::RW);
}

TEST(AccessRules, RejectsUnknownAccessAndBadReset) {
  apb::MapDocument doc = accessDoc();
  doc.rows[0].accessText = "W2C";
  doc.rows[1].resetText = "0x1FF";
  const apb::ValidationResult res = testutil::validate(doc, "apb_reg_map");
  EXPECT_FALSE(res.ok());
  EXPECT_TRUE(testutil::hasErrorContaining(res, "Access 값 'W2C'"));
  bool actionShown = false;
  for (const apb::ValidationError& e : res.errors) {
    if (e.action.contains("W1C(1 쓰면 0으로 초기화)")) { actionShown = true; }
  }
  EXPECT_TRUE(actionShown);
  EXPECT_TRUE(testutil::hasErrorContaining(res, "Reset 값 '0x1FF'"));
}

TEST(AccessRules, BlankAccessFallsBackToLegacyReadOnly) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] a", "0", "O"));
  doc.rows.append(testutil::makeRow(1, "[7:0] b", "0", "X"));
  const apb::ValidationResult res = testutil::validate(doc, "m");
  ASSERT_TRUE(res.ok());
  EXPECT_EQ(res.design.bytes[0].bits[0].access, apb::Access::RO);
  EXPECT_EQ(res.design.bytes[1].bits[0].access, apb::Access::RW);
}

TEST(AccessRules, W1cInputIsSetByHardwareAndReadFromStorage) {
  apb::MapDocument doc;
  doc.loaded = true;
  apb::AddressRow row = testutil::makeRow(0, "[7:0] flag", "1", "O");
  row.readOnlyText = "O";
  row.accessText = "W1C";
  row.resetText = "0x01";
  doc.rows.append(row);
  doc.conns.append(testutil::makeConn("flag", "7:0", "input"));
  const apb::ValidationResult res = testutil::validate(doc, "m");
  ASSERT_TRUE(res.ok()) << res.errors.first().toText().toStdString();
  const QString code = apb::VerilogGenerator::generate(res.design, "m");
  EXPECT_TRUE(code.contains("if (flag[0]) r_000[0] <= 1'b1;"));
  EXPECT_FALSE(code.contains("rd_000 = {flag[7]"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_000 = r_000;"));
}
