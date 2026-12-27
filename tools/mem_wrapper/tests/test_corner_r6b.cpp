#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "parser/InitFile.h"
#include "mem_designs.h"

TEST(MemCornerR6B, CoeAndHexMalformedBites) {
  mem::InitValues v;
  QString cause;
  QString action;
  const QString radix2 = "memory_initialization_radix=2;\n"
                         "memory_initialization_vector=1;\n";
  EXPECT_FALSE(mem::parseCoeText(radix2, v, cause, action));
  EXPECT_TRUE(cause.contains("16"));
  const QString noSemi = "memory_initialization_radix 16;\n"
                         "memory_initialization_vector=0F;\n";
  EXPECT_FALSE(mem::parseCoeText(noSemi, v, cause, action));
  const QString emptyVec = "memory_initialization_radix=16;\n"
                           "memory_initialization_vector=  , ;\n";
  EXPECT_FALSE(mem::parseCoeText(emptyVec, v, cause, action));
  EXPECT_TRUE(cause.contains("비어"));
  const QString prefix = "memory_initialization_radix=16;\n"
                         "memory_initialization_vector=0x1F;\n";
  EXPECT_FALSE(mem::parseCoeText(prefix, v, cause, action));
  EXPECT_TRUE(cause.contains("16진수가 아닙니다"));
  const QString longHex(300, 'F');
  const QString longCoe = "memory_initialization_radix=16;\n"
                          "memory_initialization_vector=" + longHex + ";\n";
  ASSERT_TRUE(mem::parseCoeText(longCoe, v, cause, action))
      << cause.toStdString();
  EXPECT_FALSE(mem::normalizeWords(v.words, 8, cause));
  EXPECT_TRUE(cause.contains("Width 8"));
  v.words.clear();
  ASSERT_TRUE(mem::parseHexText(longHex + "\n", v, cause, action));
  EXPECT_FALSE(mem::normalizeWords(v.words, 8, cause));
}

