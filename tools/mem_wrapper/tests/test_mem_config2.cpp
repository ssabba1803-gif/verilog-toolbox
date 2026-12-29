#include <QTemporaryDir>
#include <QFile>
#include <gtest/gtest.h>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::base;
using memtest::hasError;
using memtest::set;

TEST(MemConfig, ModuleNameAndUnknownSetting) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  set(d, "module name", "");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "모듈명이 비어")) << memtest::errorCauses(r)
                                                     .toStdString();
  d = memtest::sram1p();
  set(d, "module name", "1abc");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "올바른 Verilog 식별자"));
  d = memtest::sram1p();
  set(d, "modul name", "typo");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "알 수 없는 설정 이름 'modul name'"));
}

TEST(MemConfig, IpAndModeOptions) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  set(d, "ip module name", "9bad");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "IP Module Name"));
  d = memtest::sram1p();
  set(d, "mode options", "FAST_MODE");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "모드 옵션 'FAST_MODE'"));
  d = memtest::sram1p();
  set(d, "mode options", "READ_FIRST, WRITE_FIRST");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "쓰기 모드가 두 개"));
  d = memtest::sram1p();
  set(d, "mode options", "");
  set(d, "ip module name", "");
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  EXPECT_EQ(r.cfg.mode, QString("READ_FIRST"));
  EXPECT_EQ(r.cfg.ipModule, QString("blk_mem_gen"));
}

TEST(MemConfig, InitFileOnlyAllowedForRom) {
  mem::Design d = memtest::sram1p();
  set(d, "init file", "rom_init.hex");
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "Init File은 ROM에서만")) << memtest::errorCauses(r)
                                                              .toStdString();
  mem::Design r0 = base("ROM", "rom_x", 16, 8);
  set(r0, "init file", "");
  EXPECT_FALSE(mem::buildFromDesign(r0, r));
  EXPECT_TRUE(hasError(r, "ROM인데 Init File이 비어"));
  set(r0, "init file", "missing.hex");
  EXPECT_FALSE(mem::buildFromDesign(r0, r));
  EXPECT_TRUE(hasError(r, "찾을 수 없습니다"));
  set(r0, "init file", "rom_init.txt");
  EXPECT_FALSE(mem::buildFromDesign(r0, r));
  EXPECT_TRUE(hasError(r, ".hex 또는 .coe"));
}

TEST(MemConfig, InitFileTooManyValuesStopsEarly) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString hex = tmp.filePath(QStringLiteral("too_many.hex"));
  QFile f(hex);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  QString body;
  for (int i = 0; i < 40; ++i) { body += "AB\n"; }
  f.write(body.toUtf8());
  f.close();
  mem::Design r0 = base("ROM", "rom_y", 16, 8);
  set(r0, "init file", hex);
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(r0, r));
  EXPECT_TRUE(hasError(r, "많습니다")) << memtest::errorCauses(r).toStdString();
}
