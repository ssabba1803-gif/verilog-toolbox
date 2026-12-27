#include <gtest/gtest.h>
#include <QFileInfo>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "mem_test_util.h"

#ifdef MEM_HAS_XLSX_TEST
using memtest::fixture;
using memtest::hasError;

TEST(MemXlsx, TemplateRoundTrip) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath("mem_wrapper_template.xlsx");
  QString err;
  ASSERT_TRUE(mem::writeTemplate(path, err)) << err.toStdString();
  EXPECT_TRUE(QFileInfo::exists(path));
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromExcel(path, r)) << r.errorText().toStdString();
  EXPECT_EQ(r.moduleName, QString("sram_1p_example"));
  EXPECT_EQ(r.cfg.memoryType, QString("SRAM_1P"));
  EXPECT_EQ(r.cfg.depth, 1024);
  EXPECT_EQ(r.cfg.width, 8);
  EXPECT_EQ(r.ports.size(), 6);
  EXPECT_TRUE(r.verilog.contains("module sram_1p_example ("));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Write_Depth_A {1024}"));
}

TEST(MemXlsx, FiveMemoryFixturesBuild) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromExcel(fixture("sram_1p.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_EQ(r.moduleName, QString("sram_1p_example"));
  ASSERT_TRUE(mem::buildFromExcel(fixture("sram_2p.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_EQ(r.cfg.memoryType, QString("SRAM_2P"));
  ASSERT_TRUE(mem::buildFromExcel(fixture("rom_example.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.hasInit);
  EXPECT_EQ(r.initCount, 16);
  EXPECT_TRUE(r.verilog.contains("$readmemh(\"rom_example.hex\""));
  ASSERT_TRUE(mem::buildFromExcel(fixture("rom_coe.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_EQ(r.initCount, 16);
  ASSERT_TRUE(mem::buildFromExcel(fixture("sdram.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.tcl.contains("mig_7series_0"));
  ASSERT_TRUE(mem::buildFromExcel(fixture("dram.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_EQ(r.cfg.depth, 65536);
  EXPECT_EQ(r.cfg.addrWidth, 16);
}

TEST(MemXlsx, BlankRoleColumnAutoMaps) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromExcel(fixture("auto_role.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_EQ(r.ports.at(0).role, QString("clka"));
  EXPECT_EQ(r.ports.at(5).role, QString("douta"));
}

TEST(MemXlsx, ErrorFixturesAreBlockedWithExcelBadge) {
  const struct Case { const char* file; const char* needle; } cases[] = {
      {"bad_type.xlsx", "메모리 종류 'XYZ'"},
      {"bad_depth.xlsx", "Depth 1이(가) 범위"},
      {"bad_width.xlsx", "Width 2000이(가) 범위"},
      {"bad_role.xlsx", "쓰지 않는 IP 포트"},
      {"bad_missing_role.xlsx", "필수 Role 'wea'"},
      {"bad_width_mismatch.xlsx", "폭 불일치"},
      {"bad_empty_module.xlsx", "모듈명이 비어"},
      {"bad_unknown_key.xlsx", "알 수 없는 설정 이름"},
      {"bad_init_count.xlsx", "초기값 개수 3개"},
      {"bad_init_token.xlsx", "16진수가 아닙니다"}};
  for (const Case& c : cases) {
    mem::MemResult r;
    EXPECT_FALSE(mem::buildFromExcel(fixture(c.file), r)) << c.file;
    EXPECT_TRUE(hasError(r, c.needle))
        << c.file << ": " << memtest::errorCauses(r).toStdString();
    EXPECT_TRUE(r.errorText().contains("[Excel 파일 수정]")) << c.file;
    EXPECT_TRUE(r.errorText().contains("해결:")) << c.file;
  }
}
#endif
