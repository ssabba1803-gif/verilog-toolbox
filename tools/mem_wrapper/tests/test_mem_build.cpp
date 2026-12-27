#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::hasError;

namespace {

QString writeHex(const QTemporaryDir& dir, const QStringList& words) {
  const QString path = dir.filePath("rom_init.hex");
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return QString(); }
  f.write((words.join('\n') + '\n').toUtf8());
  return path;
}

}  // namespace

TEST(MemBuild, RomFromHexGeneratesInitBothWays) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  QStringList words;
  for (int i = 0; i < 16; ++i) {
    words << QString("%1").arg((i * 3) & 0xFF, 2, 16, QLatin1Char('0'))
                 .toUpper();
  }
  const QString hexPath = writeHex(dir, words);
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::rom(hexPath), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.hasInit);
  EXPECT_EQ(r.initCount, 16);
  EXPECT_EQ(r.hexText, words.join('\n') + '\n');
  EXPECT_TRUE(r.coeText.contains("memory_initialization_radix=16;"));
  EXPECT_TRUE(r.coeText.contains(words.join(", ").left(20)));
  EXPECT_TRUE(r.verilog.contains("$readmemh(\"rom_example.hex\", mem);"));
}

TEST(MemBuild, RomFromCoeFixture) {
  mem::MemResult r;
  const QString coe = memtest::fixture("rom_init.coe");
  ASSERT_TRUE(mem::buildFromDesign(memtest::rom(coe), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.hasInit);
  EXPECT_EQ(r.initCount, 16);
  EXPECT_TRUE(r.hexText.startsWith("00\n03\n06\n"));
  EXPECT_TRUE(r.hexText.endsWith("2D\n"));
  EXPECT_TRUE(r.coeText.contains("2D;"));
}

TEST(MemBuild, RomInitErrorsAreReported) {
  mem::MemResult r;
  QString cause;
  EXPECT_FALSE(mem::buildFromDesign(
      memtest::rom(memtest::fixture("bad_rom.hex")), r));
  EXPECT_TRUE(hasError(r, "초기값 개수 3개")) << memtest::errorCauses(r)
                                                       .toStdString();
  EXPECT_FALSE(mem::buildFromDesign(
      memtest::rom(memtest::fixture("bad_rom_token.hex")), r));
  EXPECT_TRUE(hasError(r, "16진수가 아닙니다")) << memtest::errorCauses(r)
                                                          .toStdString();
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  QStringList words;
  for (int i = 0; i < 15; ++i) { words << "00"; }
  words << "1FF";
  const QString hexPath = writeHex(dir, words);
  EXPECT_FALSE(mem::buildFromDesign(memtest::rom(hexPath), r));
  EXPECT_TRUE(hasError(r, "Width 8비트를 넘습니다"))
      << memtest::errorCauses(r).toStdString();
  EXPECT_TRUE(r.errorText().contains("[Excel 파일 수정]"));
}

TEST(MemBuild, ControllerModelsSdramAndDram) {
  for (const QString& type : {QString("SDRAM"), QString("DRAM")}) {
    mem::MemResult r;
    ASSERT_TRUE(mem::buildFromDesign(memtest::controller(type), r))
        << r.errorText().toStdString();
    EXPECT_FALSE(r.hasInit);
    EXPECT_TRUE(r.verilog.contains("mig_7series_0 u_ip"));
    EXPECT_TRUE(r.verilog.contains("Controller interface skeleton"));
    EXPECT_TRUE(r.verilog.contains("if (rst) begin"));
    EXPECT_TRUE(r.verilog.contains("valid_r <= 1'b1;"));
    EXPECT_TRUE(r.tcl.contains("puts \""));
  }
}
