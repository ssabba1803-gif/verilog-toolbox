#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "parser/InitFile.h"
#include "mem_designs.h"

TEST(MemCornerR6B, UppercaseCoeConvertAndRadixOnly) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString coe = dir.filePath("ROM2.COE");
  QFile f(coe);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("; c\nmemory_initialization_radix=16;\n"
          "memory_initialization_vector=0A, FF;\n");
  f.close();
  QString out;
  QString err;
  ASSERT_TRUE(mem::convertInitFile(coe, out, err)) << err.toStdString();
  EXPECT_TRUE(out.endsWith("/ROM2.hex"));
  const QString bad = dir.filePath("only_radix.coe");
  QFile b(bad);
  ASSERT_TRUE(b.open(QIODevice::WriteOnly));
  b.write("memory_initialization_radix=16;\n");
  b.close();
  QString badOut;
  EXPECT_FALSE(mem::convertInitFile(bad, badOut, err));
  EXPECT_TRUE(err.contains("vector"));
}

TEST(MemCornerR6B, MessyCaseSpaceExcelAndFormulaModuleRejected) {
#ifndef MEM_HAS_XLSX_TEST
  GTEST_SKIP() << "OpenXLSX/xlsxwriter가 연결되지 않은 빌드";
#else
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromExcel(memtest::fixture("r6_messy.xlsx"), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.verilog.contains("module r6_messy_top ("));
  EXPECT_TRUE(r.verilog.contains("[9:0] addr,"));
  EXPECT_TRUE(r.verilog.contains("[7:0] din,"));
  mem::MemResult bad;
  EXPECT_FALSE(mem::buildFromExcel(memtest::fixture("r6_formula.xlsx"), bad));
  EXPECT_TRUE(memtest::hasError(bad, "올바른 Verilog 식별자"))
      << memtest::errorCauses(bad).toStdString();
  EXPECT_TRUE(bad.verilog.isEmpty());
#endif
}

TEST(MemCornerR6B, IfdefBoundaryAllMemoryTypes) {
  QVector<mem::Design> designs;
  designs << memtest::sram1p() << memtest::sram2p()
          << memtest::rom(memtest::fixture("rom_init.hex"))
          << memtest::controller("SDRAM") << memtest::controller("DRAM");
  for (const mem::Design& d : designs) {
    mem::MemResult r;
    ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
    const QString& v = r.verilog;
    EXPECT_EQ(v.count("`ifdef FPGA_MEM"), 1);
    EXPECT_EQ(v.count("`else"), 1);
    EXPECT_EQ(v.count("`endif"), 1);
    const int a = v.indexOf("`ifdef FPGA_MEM");
    const int b = v.indexOf("`else");
    const int c = v.indexOf("`endif");
    EXPECT_GT(a, 0);
    EXPECT_GT(b, a);
    EXPECT_GT(c, b);
    const QString fpga = v.mid(a, b - a);
    const QString behav = v.mid(b, c - b);
    EXPECT_TRUE(fpga.contains(" u_ip ("));
    EXPECT_FALSE(behav.contains(" u_ip ("));
  }
}
