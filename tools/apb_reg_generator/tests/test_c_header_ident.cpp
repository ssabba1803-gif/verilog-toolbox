#include <gtest/gtest.h>
#include "generator/CHeaderInternal.h"

TEST(CHeader, MacroIdentSanitizesUnsafeNames) {
  EXPECT_EQ(apb::cheader::macroIdent("bus$0"), QString("BUS_0"));
  EXPECT_EQ(apb::cheader::macroIdent("9reg"), QString("_9REG"));
  EXPECT_EQ(apb::cheader::macroIdent("a-b.c"), QString("A_B_C"));
  EXPECT_EQ(apb::cheader::macroIdent(""), QString("_"));
}
