#include <gtest/gtest.h>
#include <cstdlib>
#include <string>
#include "parser/TopLinkConcat.h"
#include "VerilogLiteral.h"

namespace {

// 예전 Port Extractor lex::sizedLiteral 규칙을 그대로 옮긴 기준 구현.
// (차분 테스트: 통합 파서가 잘 형성된 리터럴에서 같은 폭을 내는지 본다.)
bool oldSizedLiteral(const std::string& s, int& width) {
  const size_t q = s.find('\'');
  if (q == std::string::npos || q == 0) { return false; }
  const std::string w = s.substr(0, q);
  for (char c : w) {
    if (c < '0' || c > '9') { return false; }
  }
  const std::string rest = s.substr(q + 1);
  if (rest.empty()) { return false; }
  const size_t i = (rest[0] == 's' || rest[0] == 'S') ? 1 : 0;
  if (i >= rest.size()) { return false; }
  const char b = rest[i];
  const bool ok = b == 'b' || b == 'B' || b == 'o' || b == 'O' ||
                  b == 'd' || b == 'D' || b == 'h' || b == 'H';
  if (!ok) { return false; }
  width = static_cast<int>(std::strtol(w.c_str(), nullptr, 10));
  return width > 0;
}

}  // namespace

TEST(TopConcatLiteral, UnifiedParserMatchesExtractorContract) {
  const char* corpus[] = {"13'd0", "4'hF", "8'hFF", "1'b0", "8'shFF",
                          "1'b?", "4'b1010", "8'b1010_0101", "4'o17",
                          "12'hx", "1'b0", "4'B1010", "'d12", "8'd255"};
  for (const char* s : corpus) {
    int ow = 0;
    int nw = 0;
    const bool oldOk = oldSizedLiteral(s, ow);
    const bool newOk = vpe::topconcat::lex::sizedLiteral(s, nw);
    EXPECT_EQ(newOk, oldOk) << s;
    if (oldOk && newOk) { EXPECT_EQ(nw, ow) << s; }
  }
}

TEST(TopConcatLiteral, UnifiedParserUsesSharedBits) {
  const toolbox::LiteralBits b =
      toolbox::verilogLiteralBits(QStringLiteral("4'hA"));
  ASSERT_TRUE(b.ok);
  EXPECT_EQ(b.width, 4);
  EXPECT_EQ(b.bits, QStringLiteral("1010"));
  EXPECT_EQ(b.norm, QStringLiteral("1010"));
  const toolbox::LiteralBits u =
      toolbox::verilogLiteralBits(QStringLiteral("'d12"));
  ASSERT_TRUE(u.ok);
  EXPECT_FALSE(u.sized);
  EXPECT_EQ(u.width, 0);
  EXPECT_EQ(u.norm, QStringLiteral("1100"));
}

TEST(TopConcatLiteral, SizeUnderscoreAndParamWidth) {
  int w = 0;
  EXPECT_TRUE(vpe::topconcat::lex::sizedLiteral("1_6'hFF", w));
  EXPECT_EQ(w, 16);
  const toolbox::LiteralShape sh =
      toolbox::parseVerilogLiteral(QStringLiteral("WIDTH'hFF"));
  ASSERT_TRUE(sh.ok);
  EXPECT_TRUE(sh.sized);
  EXPECT_FALSE(sh.widthKnown);
  EXPECT_EQ(sh.widthExpr, QStringLiteral("WIDTH"));
  EXPECT_FALSE(toolbox::verilogLiteralBits(QStringLiteral("WIDTH'hFF")).ok);
  EXPECT_FALSE(vpe::topconcat::lex::sizedLiteral("WIDTH'hFF", w));
  EXPECT_FALSE(vpe::topconcat::lex::sizedLiteral("4'hG", w));
}
