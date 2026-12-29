#include <gtest/gtest.h>
#include <QRegularExpression>
#include <QString>
#include "VerilogLiteral.h"
#include "parser/TokenRules.h"

namespace {

// 예전 TokenRules::isConstLiteral 정규식(차분 테스트용 기준).
bool oldIsConstLiteral(const QString& s) {
  static const QRegularExpression re(QStringLiteral(
      "^(?:[1-9][0-9_]*)?'[sS]?(?:[bB][01xXzZ?][01xXzZ?_]*|"
      "[oO][0-7xXzZ?][0-7xXzZ?_]*|[dD][0-9][0-9_]*|"
      "[hH][0-9a-fA-FxXzZ?][0-9a-fA-FxXzZ?_]*)$"));
  return re.match(s).hasMatch();
}

}  // namespace

TEST(VerilogLiteral, SizedLiteralFields) {
  const toolbox::LiteralShape s =
      toolbox::parseVerilogLiteral(QStringLiteral("8'hFF"));
  ASSERT_TRUE(s.ok);
  EXPECT_TRUE(s.sized);
  EXPECT_TRUE(s.widthKnown);
  EXPECT_EQ(s.width, 8);
  EXPECT_EQ(s.base, 'h');
  EXPECT_EQ(s.digits, QStringLiteral("ff"));
  const toolbox::LiteralBits b =
      toolbox::verilogLiteralBits(QStringLiteral("8'hFF"));
  ASSERT_TRUE(b.ok);
  EXPECT_EQ(b.bits, QStringLiteral("11111111"));
  EXPECT_EQ(b.norm, QStringLiteral("11111111"));
}

TEST(VerilogLiteral, UnsizedSignedAndUnderscore) {
  const toolbox::LiteralBits u =
      toolbox::verilogLiteralBits(QStringLiteral("'d12"));
  ASSERT_TRUE(u.ok);
  EXPECT_FALSE(u.sized);
  EXPECT_EQ(u.width, 0);
  EXPECT_EQ(u.bits, QStringLiteral("1100"));
  EXPECT_EQ(u.norm, QStringLiteral("1100"));
  const toolbox::LiteralShape sg =
      toolbox::parseVerilogLiteral(QStringLiteral("8'shFF"));
  ASSERT_TRUE(sg.ok);
  EXPECT_TRUE(sg.isSigned);
  EXPECT_EQ(sg.width, 8);
  EXPECT_EQ(toolbox::verilogLiteralBits(QStringLiteral("8'shFF")).norm,
            QStringLiteral("11111111"));
  const toolbox::LiteralBits us =
      toolbox::verilogLiteralBits(QStringLiteral("8'b1010_0101"));
  ASSERT_TRUE(us.ok);
  EXPECT_EQ(us.bits, QStringLiteral("10100101"));
  const toolbox::LiteralBits sz =
      toolbox::verilogLiteralBits(QStringLiteral("1_6'hFF"));
  ASSERT_TRUE(sz.ok);
  EXPECT_EQ(sz.width, 16);
  EXPECT_EQ(sz.norm, QStringLiteral("11111111"));
  EXPECT_EQ(toolbox::verilogLiteralBits(QStringLiteral("4'o17")).norm,
            QStringLiteral("1111"));
  EXPECT_EQ(toolbox::verilogLiteralBits(QStringLiteral("4'b0011")).norm,
            QStringLiteral("11"));
}

TEST(VerilogLiteral, XZDigits) {
  const toolbox::LiteralBits b =
      toolbox::verilogLiteralBits(QStringLiteral("4'b1x0z"));
  ASSERT_TRUE(b.ok);
  EXPECT_TRUE(b.hasXZ);
  EXPECT_EQ(b.bits, QStringLiteral("1x0z"));
  EXPECT_EQ(b.norm, QStringLiteral("1x0z"));
  const toolbox::LiteralBits h =
      toolbox::verilogLiteralBits(QStringLiteral("4'hx"));
  ASSERT_TRUE(h.ok);
  EXPECT_EQ(h.bits, QStringLiteral("xxxx"));
  const toolbox::LiteralBits q =
      toolbox::verilogLiteralBits(QStringLiteral("1'b?"));
  ASSERT_TRUE(q.ok);
  EXPECT_TRUE(q.hasXZ);
  EXPECT_EQ(q.norm, QStringLiteral("?"));
}

TEST(VerilogLiteral, ParameterWidthIsSizedButUnknown) {
  const toolbox::LiteralShape p =
      toolbox::parseVerilogLiteral(QStringLiteral("WIDTH'hFF"));
  ASSERT_TRUE(p.ok);
  EXPECT_TRUE(p.sized);
  EXPECT_FALSE(p.widthKnown);
  EXPECT_EQ(p.widthExpr, QStringLiteral("WIDTH"));
  EXPECT_EQ(p.digits, QStringLiteral("ff"));
  EXPECT_FALSE(toolbox::isVerilogLiteral(QStringLiteral("WIDTH'hFF")));
  EXPECT_FALSE(toolbox::verilogLiteralBits(QStringLiteral("WIDTH'hFF")).ok);
}

TEST(VerilogLiteral, RejectsMalformedAndDiffersFromOldRegexNowhere) {
  const char* corpus[] = {"1'b0", "8'b1010_0101", "4'o17", "8'd255",
                          "4'hF", "12'hx", "'d12", "4'B1010", "1'b?",
                          "8'shFF", "8'Sd255", "1_6'hFF", "'sb1",
                          "1'b7", "2'o9", "4'dF", "4'dx", "8'hG",
                          "1'b2", "1'o8", "1'b", "1'b_0", "4'd1a",
                          "8'd1_x", "4'b1.0", "0'h0", "00'h1", "08'h1",
                          "0'b1", "0'd0", "", " 4'hF", "4'hF ", "W'h1"};
  for (const char* s : corpus) {
    const QString q = QString::fromUtf8(s);
    EXPECT_EQ(top::isConstLiteral(q), oldIsConstLiteral(q)) << s;
    EXPECT_EQ(toolbox::isVerilogLiteral(q), oldIsConstLiteral(q)) << s;
  }
}

TEST(VerilogLiteral, BitsRejectMalformed) {
  for (const char* bad : {"1'b7", "4'dF", "8'hG", "1'b_0", "0'h0", "4'x1",
                          "W'hFF", "abc", "''", "4'h"}) {
    EXPECT_FALSE(toolbox::verilogLiteralBits(QString::fromUtf8(bad)).ok)
        << bad;
  }
}

TEST(VerilogLiteral, RejectsHugeWidthAndDigits) {
  EXPECT_FALSE(toolbox::verilogLiteralBits(QStringLiteral("100000000'b0"))
                   .ok);
  EXPECT_FALSE(toolbox::isVerilogLiteral(QStringLiteral("100000000'b0")));
  const QString huge =
      QStringLiteral("'b") + QString(2000000, QLatin1Char('0'));
  EXPECT_FALSE(toolbox::verilogLiteralBits(huge).ok);
  const auto ok = toolbox::verilogLiteralBits(QStringLiteral("8'b101"));
  EXPECT_TRUE(ok.ok);
  EXPECT_EQ(ok.bits, QStringLiteral("00000101"));
}
