#include <gtest/gtest.h>
#include "parser/ConfigParse.h"
#include "parser/TextCheck.h"
#include "roles/RoleTable.h"

TEST(MemRoles, TypesAndDefaultRoleTables) {
  for (const char* t : {"SRAM_1P", "SRAM_2P", "ROM", "SDRAM", "DRAM"}) {
    EXPECT_TRUE(mem::memoryTypeKnown(QString::fromLatin1(t))) << t;
  }
  EXPECT_FALSE(mem::memoryTypeKnown("XYZ"));
  EXPECT_EQ(mem::rolesFor("SRAM_1P").size(), 6);
  EXPECT_EQ(mem::rolesFor("SRAM_2P").size(), 9);
  EXPECT_EQ(mem::rolesFor("ROM").size(), 4);
  EXPECT_EQ(mem::rolesFor("SDRAM").size(), 8);
  EXPECT_EQ(mem::rolesFor("DRAM").size(), mem::rolesFor("SDRAM").size());
  EXPECT_EQ(QString(mem::rolesFor("DRAM").at(0).name), QString("clk"));
  mem::RoleDef rd;
  EXPECT_TRUE(mem::findRole(mem::rolesFor("SRAM_1P"), "addra", rd));
  EXPECT_EQ(mem::expectedWidth(rd, 10, 8), 10);
  EXPECT_TRUE(mem::findRole(mem::rolesFor("SRAM_1P"), "wea", rd));
  EXPECT_EQ(mem::expectedWidth(rd, 10, 8), 1);
  EXPECT_TRUE(mem::findRole(mem::rolesFor("ROM"), "douta", rd));
  EXPECT_EQ(mem::expectedWidth(rd, 10, 8), 8);
  EXPECT_FALSE(mem::findRole(mem::rolesFor("ROM"), "dina", rd));
  EXPECT_TRUE(mem::roleListText(mem::rolesFor("ROM")).contains("douta"));
  EXPECT_TRUE(mem::roleListText(mem::rolesFor("ROM")).contains("addra"));
}

TEST(MemAddrWidth, ComputedFromDepth) {
  EXPECT_EQ(mem::addrWidthFor(2), 1);
  EXPECT_EQ(mem::addrWidthFor(3), 2);
  EXPECT_EQ(mem::addrWidthFor(1024), 10);
  EXPECT_EQ(mem::addrWidthFor(1000), 10);
  EXPECT_EQ(mem::addrWidthFor(4096), 12);
  EXPECT_EQ(mem::addrWidthFor(65536), 16);
  EXPECT_EQ(mem::addrWidthFor(1048576), 20);
}

TEST(MemText, IdentifierAndTokenRules) {
  EXPECT_TRUE(mem::isIdentifier("mem_a$1"));
  EXPECT_FALSE(mem::isIdentifier("1abc"));
  EXPECT_FALSE(mem::isIdentifier("module"));
  EXPECT_FALSE(mem::isIdentifier("a-b"));
  EXPECT_FALSE(mem::isIdentifier(""));
  EXPECT_TRUE(mem::isAllDigits("1024"));
  EXPECT_FALSE(mem::isAllDigits(""));
  EXPECT_FALSE(mem::isAllDigits("12a"));
  const QStringList t = mem::splitTokens("READ_FIRST, WRITE_FIRST;x");
  EXPECT_EQ(t.size(), 3);
  EXPECT_EQ(t.at(2), QString("x"));
  EXPECT_EQ(mem::normalizeKey("  Module   Name "), QString("module name"));
}
