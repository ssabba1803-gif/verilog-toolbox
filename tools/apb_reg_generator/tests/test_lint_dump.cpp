#include <gtest/gtest.h>
#include <QString>
#include "generator/VerilogGenerator.h"
#include "lint_dump_util.h"
#include "test_util.h"

namespace {

QString generateDump(apb::MapDocument& doc, const QString& module) {
  const apb::ValidationResult result = testutil::validate(doc, module);
  if (!result.ok()) {
    ADD_FAILURE() << result.errors.first().toText().toStdString();
    return QString();
  }
  const QString code = apb::VerilogGenerator::generate(result.design, module);
  EXPECT_TRUE(lintdump::dumpModule(module, code));
  return code;
}

}  // namespace

TEST(LintDump, MixedRwRoInputAndPstrb) {
  apb::MapDocument doc = testutil::baseDoc();
  const QString code = generateDump(doc, "apb_base_mixed");
  EXPECT_TRUE(code.contains("module apb_base_mixed ("));
  EXPECT_TRUE(code.contains("if (PSTRB[1])"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_002 = {cfgA[15]"));
}

namespace {

apb::AddressRow accessRow(int address, const QString& bits,
                          const QString& access, const QString& reset,
                          const QString& dec = QStringLiteral("0")) {
  apb::AddressRow row = testutil::makeRow(address, bits, dec, "X");
  row.accessText = access;
  row.resetText = reset;
  return row;
}

}  // namespace

TEST(LintDump, W1cAndNonZeroReset) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(accessRow(0, "[7:0] stat", "W1C", "0x0F"));
  doc.rows.append(accessRow(1, "[7:0] ctrl", "RW", "0x5A"));
  const QString code = generateDump(doc, "apb_w1c_reset");
  EXPECT_TRUE(code.contains("r_000 <= 8'h0F;"));
  EXPECT_TRUE(code.contains("r_001 <= 8'h5A;"));
  EXPECT_TRUE(code.contains("APB4 access: RW/RO/W1C/RC, Reset"));
  EXPECT_TRUE(code.contains("(8'hFF ^ (PWDATA[7:0] & 8'hFF))"));
  EXPECT_TRUE(code.contains("if (PSTRB[1]) r_001 <= PWDATA[15:8];"));
}

TEST(LintDump, RcReadClearAndReset) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(accessRow(0, "[7:0] evt", "RC", "8'hA5"));
  const QString code = generateDump(doc, "apb_rc_reset");
  EXPECT_TRUE(code.contains("r_000 <= 8'hA5;"));
  EXPECT_TRUE(code.contains("if (PSEL && PENABLE && !PWRITE)"));
  EXPECT_TRUE(code.contains("r_000 <= r_000 & 8'h00;"));
}

TEST(LintDump, InputBigEndianTwoAddresses) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA[15:8]", "0", "O"));
  doc.rows.append(testutil::makeRow(1, "[7:0] cfgA[7:0]", "0", "O"));
  doc.conns.append(testutil::makeConn("cfgA", "15:0", "input"));
  const QString code = generateDump(doc, "apb_input_bigendian");
  EXPECT_TRUE(code.contains("wire [7:0] rd_000 = {cfgA[15]"));
  EXPECT_TRUE(code.contains(
      "9'h000: rdata_mux = {8'h00, 8'h00, rd_001, rd_000};"));
}

TEST(LintDump, ReverseRunOutputPort) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(
      0, "[4] rev[3], [5] rev[2], [6] rev[1], [7] rev[0], [3:0] lo"));
  doc.conns.append(testutil::makeConn("rev", "3:0", "output"));
  const QString code = generateDump(doc, "apb_reverse_run");
  EXPECT_TRUE(code.contains(
      "assign REG_rev[3:0] = {r_000[4], r_000[5], r_000[6], r_000[7]};"));
  EXPECT_TRUE(code.contains("assign rev = REG_rev;"));
}