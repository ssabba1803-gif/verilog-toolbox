#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "parser/InitFile.h"

namespace {

bool writeFile(const QString& path, const QString& text) {
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  return f.write(text.toUtf8()) == text.toUtf8().size();
}

QString readFile(const QString& path) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(f.readAll());
}

const char* kHex = "// comment\n00\n1F\nAB_CD\n  ff \n";

}  // namespace

TEST(MemInit, HexParsesCommentsAndTokens) {
  mem::InitValues v;
  QString cause;
  QString action;
  ASSERT_TRUE(mem::parseHexText(kHex, v, cause, action)) << cause.toStdString();
  ASSERT_EQ(v.words.size(), 4);
  EXPECT_EQ(v.words.at(0), QString("00"));
  EXPECT_EQ(v.words.at(2), QString("ABCD"));
  EXPECT_EQ(v.words.at(3), QString("ff"));
  EXPECT_FALSE(v.fromCoe);
}

TEST(MemInit, HexRejectsBadAndEmpty) {
  mem::InitValues v;
  QString cause;
  QString action;
  EXPECT_FALSE(mem::parseHexText("00\nZZ\n", v, cause, action));
  EXPECT_TRUE(cause.contains("16진수가 아닙니다")) << cause.toStdString();
  EXPECT_FALSE(mem::parseHexText("  // only comment\n", v, cause, action));
  EXPECT_TRUE(cause.contains("비어 있습니다")) << cause.toStdString();
}

TEST(MemInit, CoeParsesAndRejectsBadFormat) {
  mem::InitValues v;
  QString cause;
  QString action;
  const QString coe =
      "; header\nmemory_initialization_radix=16;\n"
      "memory_initialization_vector=\n00, 01,\n0F;\n";
  ASSERT_TRUE(mem::parseCoeText(coe, v, cause, action)) << cause.toStdString();
  ASSERT_EQ(v.words.size(), 3);
  EXPECT_EQ(v.words.at(2), QString("0F"));
  EXPECT_TRUE(v.fromCoe);
  EXPECT_FALSE(mem::parseCoeText("memory_initialization_vector=00;\n",
                                 v, cause, action));
  EXPECT_TRUE(cause.contains("radix")) << cause.toStdString();
  EXPECT_FALSE(mem::parseCoeText(
      "memory_initialization_radix=2;\nmemory_initialization_vector=0;\n",
      v, cause, action));
  EXPECT_FALSE(mem::parseCoeText(
      "memory_initialization_radix=16;\nmemory_initialization_vector=00\n",
      v, cause, action));
  EXPECT_TRUE(cause.contains("';'")) << cause.toStdString();
}
