#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "parser/InitFile.h"

namespace {
bool writeText(const QString& path, const QString& text) {
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  return f.write(text.toUtf8()) == text.toUtf8().size();
}
}

TEST(MemCornerR6, CoeRadixAllowsSpacesAroundEquals) {
  mem::InitValues v;
  QString cause, action;
  const QString coe = "; hdr\nmemory_initialization_radix = 16;\n"
                      "MEMORY_INITIALIZATION_VECTOR =\n0a, 1B, FF;\n";
  ASSERT_TRUE(mem::parseCoeText(coe, v, cause, action)) << cause.toStdString();
  ASSERT_EQ(v.words.size(), 3);
  EXPECT_EQ(v.words.at(0), QString("0a"));
}

TEST(MemCornerR6, ConvertUppercaseExtensionAndEmptyFile) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString up = dir.filePath("ROM.HEX");
  ASSERT_TRUE(writeText(up, "0a\nff\n"));
  QString out, err;
  ASSERT_TRUE(mem::convertInitFile(up, out, err)) << err.toStdString();
  EXPECT_TRUE(out.endsWith("/ROM.coe"));
  const QString empty = dir.filePath("empty.hex");
  ASSERT_TRUE(writeText(empty, "  \n// only comment\n"));
  QString badOut;
  EXPECT_FALSE(mem::convertInitFile(empty, badOut, err));
  EXPECT_TRUE(err.contains("비어 있습니다")) << err.toStdString();
}
