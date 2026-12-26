#include <gtest/gtest.h>
#include "parser/RowValidator.h"
#include "parser/TokenRules.h"
#include "test_util.h"

TEST(ConstLiteral, AcceptsValidLiteralPerBase) {
  for (const char* ok : {"1'b0", "8'b1010_0101", "4'o17", "8'd255",
                         "4'hF", "12'hx", "'d12", "4'B1010", "1'b?"}) {
    EXPECT_TRUE(top::isConstLiteral(ok)) << ok;
  }
}

TEST(ConstLiteral, RejectsDigitsOutsideItsBase) {
  for (const char* bad : {"1'b7", "2'o9", "4'dF", "4'dx", "8'hG",
                          "1'b2", "1'o8", "1'b", "1'b_0", "4'd1a",
                          "8'd1_x", "4'b1.0"}) {
    EXPECT_FALSE(top::isConstLiteral(bad)) << bad;
  }
}

TEST(ConstLiteral, BadLiteralStaysInvalidRowError) {
  QVector<top::SourceError> errors;
  top::InputRow row =
      testutil::makeRow(8, "input", "1", "x", "1'b7", "const");
  top::validateRow(row, "su1_m.xlsx", errors);
  EXPECT_FALSE(row.valid);
  EXPECT_TRUE(testutil::hasErrorAtRow(errors, 8, "Verilog 식별자"));
}

TEST(ConstLiteral, SignedSpecifierAndNonZeroSize) {
  for (const char* ok : {"8'shFF", "8'Sd255", "1_6'hFF", "'sb1"}) {
    EXPECT_TRUE(top::isConstLiteral(ok)) << ok;
  }
  for (const char* bad : {"0'h0", "00'h1", "08'h1", "0'b1", "0'd0"}) {
    EXPECT_FALSE(top::isConstLiteral(bad)) << bad;
  }
}
