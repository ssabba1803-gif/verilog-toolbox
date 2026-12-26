#include <gtest/gtest.h>
#include <QString>
#include "generator/VerilogGenerator.h"
#include "test_util.h"

namespace {

apb::MapDocument singleDoc(int address, const QString& fields,
                           const QString& init = QStringLiteral("0"),
                           const QString& ro = QStringLiteral("X")) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(address, fields, init, ro));
  return doc;
}

QString generateOk(apb::MapDocument& doc) {
  const apb::ValidationResult result = testutil::validate(doc);
  EXPECT_TRUE(result.ok()) << result.errors.first().toText().toStdString();
  return apb::VerilogGenerator::generate(result.design, "apb_reg_map");
}

}  // namespace

TEST(AttackApb, Address511BuildsAnd512OrBadAddressIsRejected) {
  apb::MapDocument ok = singleDoc(511, QStringLiteral("[7:0] hi"), "171");
  const QString code = generateOk(ok);
  EXPECT_TRUE(code.contains("reg [7:0] r_511;"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_511 = r_511;"));
  EXPECT_TRUE(code.contains(
      "9'h1FC: rdata_mux = {8'h00, 8'h00, 8'h00, rd_511};"));
  EXPECT_TRUE(code.contains("       9'h1FC: begin"));
  EXPECT_TRUE(code.contains("if (PSTRB[3]) r_511 <= PWDATA[31:24];"));
  EXPECT_TRUE(code.contains("r_511 <= 8'hAB;"));

  apb::MapDocument over = singleDoc(0, QStringLiteral("[7:0] x"));
  over.rows[0].addressText = QStringLiteral("512");
  over.rows[0].address = 512;
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(over),
                                           "511을 초과"));
  apb::MapDocument neg = singleDoc(0, QStringLiteral("[7:0] x"));
  neg.rows[0].addressText = QStringLiteral("-7");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(neg), "음수"));
  apb::MapDocument junk = singleDoc(0, QStringLiteral("[7:0] x"));
  junk.rows[0].addressText = QStringLiteral("#ERROR");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(junk),
                                           "숫자가 아닙니다"));
  apb::MapDocument dup;
  dup.loaded = true;
  dup.rows.append(testutil::makeRow(0, QStringLiteral("[7:0] a")));
  dup.rows.append(testutil::makeRow(1, QStringLiteral("[7:0] b")));
  dup.rows[1].addressText = QStringLiteral("0");
  const apb::ValidationResult dr = testutil::validate(dup);
  EXPECT_TRUE(testutil::hasErrorContaining(dr, "Address 중복"));
  EXPECT_TRUE(testutil::hasErrorContaining(dr, "변경되었습니다"));
}

TEST(AttackApb, ReadOnlyZeroLowercaseAndInitialBounds) {
  apb::MapDocument zero = singleDoc(0, QStringLiteral("[7:0] a"));
  zero.rows[0].readOnlyText = QStringLiteral("0");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(zero),
                                           "허용되지 않습니다"));
  apb::MapDocument lower = singleDoc(0, QStringLiteral("[7:0] a"));
  lower.rows[0].readOnlyText = QStringLiteral("o");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(lower),
                                           "허용되지 않습니다"));
  apb::MapDocument minus = singleDoc(0, QStringLiteral("[7:0] a"), "-1");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(minus), "음수"));
  apb::MapDocument big = singleDoc(0, QStringLiteral("[7:0] a"), "256");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(big),
                                           "255를 초과"));
  apb::MapDocument blank = singleDoc(0, QStringLiteral("[7:0] a"), "");
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(blank), "비어"));
}

TEST(AttackApb, ReversedRegisterAndSignalRangesAreRejected) {
  apb::MapDocument reg = singleDoc(0, QStringLiteral("[0:3] low"));
  EXPECT_TRUE(testutil::hasErrorContaining(testutil::validate(reg), "역순"));
  apb::MapDocument sig =
      singleDoc(0, QStringLiteral("[3:0] low[0:3]"));
  const apb::ValidationResult r = testutil::validate(sig);
  EXPECT_FALSE(r.ok());
  EXPECT_TRUE(testutil::hasErrorContaining(r, "역순"));
}
