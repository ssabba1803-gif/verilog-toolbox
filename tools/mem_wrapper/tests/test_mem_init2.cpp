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

TEST(MemInit, FormatsAndRoundTrips) {
  QStringList words = {"00", "1F", "AB", "FF"};
  const QString coe = mem::formatCoe(words);
  EXPECT_TRUE(coe.contains("memory_initialization_radix=16;"));
  EXPECT_TRUE(coe.contains("memory_initialization_vector="));
  mem::InitValues v;
  QString cause;
  QString action;
  ASSERT_TRUE(mem::parseCoeText(coe, v, cause, action)) << cause.toStdString();
  EXPECT_EQ(v.words, words);
  const QString hex = mem::formatHex(v.words);
  EXPECT_EQ(hex, QString("00\n1F\nAB\nFF\n"));
  ASSERT_TRUE(mem::parseHexText(hex, v, cause, action));
  EXPECT_EQ(mem::formatCoe(v.words), coe);
}

TEST(MemInit, NormalizeWordsChecksWidthBits) {
  QStringList w = {"0", "ff", "1FF"};
  QString cause;
  EXPECT_FALSE(mem::normalizeWords(w, 8, cause));
  EXPECT_TRUE(cause.contains("Width 8비트를 넘습니다")) << cause.toStdString();
  QStringList ok = {"0", "ff", "A"};
  ASSERT_TRUE(mem::normalizeWords(ok, 8, cause));
  EXPECT_EQ(ok, (QStringList{"00", "FF", "0A"}));
  QStringList wide = {"3FF", "400"};
  EXPECT_FALSE(mem::normalizeWords(wide, 10, cause));
  EXPECT_TRUE(cause.contains("2번째")) << cause.toStdString();
  QStringList wideOk = {"3FF", "001"};
  EXPECT_TRUE(mem::normalizeWords(wideOk, 10, cause));
  EXPECT_EQ(mem::digitCountFor(8), 2);
  EXPECT_EQ(mem::digitCountFor(10), 3);
}

TEST(MemInit, ConvertFileBothDirections) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString hexPath = dir.filePath("rom.hex");
  ASSERT_TRUE(writeFile(hexPath, "0a\nff\n01\n"));
  QString outPath;
  QString error;
  ASSERT_TRUE(mem::convertInitFile(hexPath, outPath, error))
      << error.toStdString();
  EXPECT_EQ(outPath, dir.filePath("rom.coe"));
  const QString coe = readFile(outPath);
  EXPECT_TRUE(coe.contains("memory_initialization_radix=16;"));
  EXPECT_TRUE(coe.contains("0A, FF, 01;"));
  QString backPath;
  ASSERT_TRUE(mem::convertInitFile(outPath, backPath, error))
      << error.toStdString();
  EXPECT_EQ(backPath, hexPath);
  EXPECT_EQ(readFile(hexPath), QString("0A\nFF\n01\n"));
  const QString badPath = dir.filePath("bad.coe");
  ASSERT_TRUE(writeFile(badPath, "memory_initialization_radix=2;\n"));
  QString badOut;
  EXPECT_FALSE(mem::convertInitFile(badPath, badOut, error));
  EXPECT_FALSE(error.isEmpty());
  EXPECT_FALSE(mem::convertInitFile(dir.filePath("x.txt"), badOut, error));
}
