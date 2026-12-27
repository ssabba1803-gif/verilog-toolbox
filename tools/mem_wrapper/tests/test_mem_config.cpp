#include <gtest/gtest.h>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::base;
using memtest::hasError;
using memtest::set;

TEST(MemConfig, ValidSram1pBuildFields) {
  const mem::Design d = memtest::sram1p();
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  EXPECT_EQ(r.moduleName, QString("sram_1p_example"));
  EXPECT_EQ(r.outputName, QString("sram_1p_example.v"));
  EXPECT_EQ(r.tclName, QString("create_sram_1p_example_ip.tcl"));
  EXPECT_EQ(r.hexName, QString("sram_1p_example.hex"));
  EXPECT_EQ(r.coeName, QString("sram_1p_example.coe"));
  EXPECT_EQ(r.cfg.depth, 1024);
  EXPECT_EQ(r.cfg.width, 8);
  EXPECT_EQ(r.cfg.addrWidth, 10);
  EXPECT_EQ(r.cfg.ipModule, QString("blk_mem_gen"));
  EXPECT_EQ(r.cfg.mode, QString("READ_FIRST"));
  EXPECT_EQ(r.ports.size(), 6);
  EXPECT_FALSE(r.hasInit);
}

TEST(MemConfig, AddrWidthAutoAndMismatch) {
  mem::Design d = memtest::sram1p();
  set(d, "addr width", "12");
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "Addr Width '12'")) << memtest::errorCauses(r)
                                                       .toStdString();
  set(d, "addr width", "10");
  EXPECT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  set(d, "addr width", "");
  EXPECT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  EXPECT_EQ(r.cfg.addrWidth, 10);
}

TEST(MemConfig, BadMemoryTypeRejected) {
  mem::Design d = memtest::sram1p();
  set(d, "memory type", "XYZ");
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "메모리 종류 'XYZ'")) << memtest::errorCauses(r)
                                                        .toStdString();
  EXPECT_TRUE(r.errorText().contains("[Excel 파일 수정]"));
  EXPECT_TRUE(r.errorText().contains("원인:"));
  EXPECT_TRUE(r.errorText().contains("해결:"));
}

TEST(MemConfig, DepthAndWidthRanges) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  set(d, "depth", "1");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "Depth 1이(가) 범위")) << memtest::errorCauses(r)
                                                          .toStdString();
  d = memtest::sram1p();
  set(d, "depth", "2000000");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "범위를 벗어났습니다"));
  d = memtest::sram1p();
  set(d, "width", "0");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "Width 0이(가) 범위"));
  d = memtest::sram1p();
  set(d, "width", "2000");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  d = memtest::sram1p();
  set(d, "depth", "abc");
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "Depth 값 'abc'"));
}
