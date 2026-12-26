#include <gtest/gtest.h>
#include "apb_attack_util.h"

TEST(AttackApbRtl, MixedRwRoInSameWordHonoursPstrb) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, QStringLiteral("[7:0] rw0")));
  doc.rows.append(testutil::makeRow(1, QStringLiteral("[7:0] ro1"), "18",
                                    QStringLiteral("O")));
  doc.rows.append(testutil::makeRow(2, QStringLiteral("[7:0] rw2")));
  doc.rows.append(testutil::makeRow(3, QStringLiteral("[7:0] ro3"), "0",
                                    QStringLiteral("O")));
  const QString code = attackutil::generateOk(doc);
  EXPECT_TRUE(code.contains("if (PSTRB[0]) r_000 <= PWDATA[7:0];"));
  EXPECT_TRUE(code.contains("if (PSTRB[2]) r_002 <= PWDATA[23:16];"));
  EXPECT_FALSE(code.contains("if (PSTRB[1])"));
  EXPECT_FALSE(code.contains("if (PSTRB[3])"));
  EXPECT_TRUE(code.contains("r_001 <= 8'h12;"));
  EXPECT_TRUE(code.contains(
      "9'h000: rdata_mux = {rd_003, rd_002, rd_001, rd_000};"));
  EXPECT_TRUE(code.contains("        default: begin end\n      endcase"));
  EXPECT_TRUE(code.contains("        default: rdata_mux = 32'h00000000;"));
  attackutil::expectBalanced(code);
  attackutil::expectRegWireDeclaredOnce(code);
}

TEST(AttackApbRtl, NonConsecutiveBitSliceGetsPerBitAssigns) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, QStringLiteral(
      "[0] s[3], [1] r1, [2] s[2], [3] r2, [4] s[1], [5] r3, [6] s[0], "
      "[7] r4")));
  doc.conns.append(testutil::makeConn(QStringLiteral("s"),
                                      QStringLiteral("3:0"),
                                      QStringLiteral("output")));
  const QString code = attackutil::generateOk(doc);
  EXPECT_TRUE(code.contains("assign REG_s[0] = r_000[6];"));
  EXPECT_TRUE(code.contains("assign REG_s[1] = r_000[4];"));
  EXPECT_TRUE(code.contains("assign REG_s[2] = r_000[2];"));
  EXPECT_TRUE(code.contains("assign REG_s[3] = r_000[0];"));
  EXPECT_TRUE(code.contains("output wire [3:0]  s"));
  EXPECT_TRUE(code.contains("assign s = REG_s;"));
  attackutil::expectBalanced(code);
  attackutil::expectRegWireDeclaredOnce(code);
}

TEST(AttackApbRtl, BaseAndReversedRunStayBalanced) {
  apb::MapDocument base = testutil::baseDoc();
  const QString c1 = attackutil::generateOk(base);
  attackutil::expectBalanced(c1);
  attackutil::expectRegWireDeclaredOnce(c1);
  apb::MapDocument rev;
  rev.loaded = true;
  rev.rows.append(testutil::makeRow(
      0, QStringLiteral("[4] rev[3], [5] rev[2], [6] rev[1], [7] rev[0], "
                        "[3:0] lo")));
  rev.conns.append(testutil::makeConn(QStringLiteral("rev"),
                                      QStringLiteral("3:0"),
                                      QStringLiteral("output")));
  const QString c2 = attackutil::generateOk(rev);
  attackutil::expectBalanced(c2);
  attackutil::expectRegWireDeclaredOnce(c2);
}
