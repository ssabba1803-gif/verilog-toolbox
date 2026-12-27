#include <gtest/gtest.h>
#include "parser/ConstantRules.h"

TEST(BypassCore, ConstantParsingAndFormatting) {
  using bypass::parseConstant;
  const bypass::ConstValue dec = parseConstant("42");
  ASSERT_TRUE(dec.ok);
  EXPECT_EQ(dec.value, 42u);
  EXPECT_FALSE(dec.hasSize);
  const bypass::ConstValue hex = parseConstant("0xFF");
  ASSERT_TRUE(hex.ok);
  EXPECT_EQ(hex.value, 255u);
  EXPECT_EQ(hex.size, 8);
  const bypass::ConstValue sized = parseConstant("8'hA5");
  ASSERT_TRUE(sized.ok);
  EXPECT_EQ(sized.value, 165u);
  EXPECT_EQ(sized.size, 8);
  const bypass::ConstValue bin = parseConstant("4'b1010");
  ASSERT_TRUE(bin.ok);
  EXPECT_EQ(bin.value, 10u);
  EXPECT_FALSE(parseConstant("4'b10101").ok);
  EXPECT_FALSE(parseConstant("8'hZZ").ok);
  EXPECT_FALSE(parseConstant("abc").ok);
  EXPECT_EQ(bypass::formatConstant(hex, 8, "0xFF"), QString("8'hFF"));
  EXPECT_EQ(bypass::formatConstant(hex, 16, "0xFF"), QString("16'hFF"));
  EXPECT_EQ(bypass::formatConstant(bin, 4, "4'b1010"), QString("4'b1010"));
  EXPECT_EQ(bypass::formatConstant(bin, 8, "4'b1010"), QString("8'hA"));
  EXPECT_EQ(bypass::formatConstant(parseConstant("1"), 1, "1"),
            QString("1'b1"));
  EXPECT_EQ(bypass::formatConstant(hex, 12, "0xFF"), QString("12'hFF"));
  EXPECT_EQ(bypass::formatConstant(hex, -1, "0xFF"), QString("8'hFF"));
}
