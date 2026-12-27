#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"
#include "mem_designs.h"

namespace {

QString tempHex(const QTemporaryDir& dir) {
  const QString path = dir.filePath("rom_init.hex");
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return QString(); }
  f.write("00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n0A\n0B\n0C\n0D\n0E\n0F\n");
  return path;
}

}  // namespace

TEST(MemTcl, Sram1pTclSetsBlkMemGenConfig) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::sram1p(), r))
      << r.errorText().toStdString();
  const QString& t = r.tcl;
  EXPECT_TRUE(t.contains("create_ip -name blk_mem_gen -vendor xilinx.com "
                         "-library ip -module_name blk_mem_gen"));
  EXPECT_TRUE(t.contains("set_property -dict [list \\"));
  EXPECT_TRUE(t.contains("CONFIG.Memory_Type {Single_Port_RAM}"));
  EXPECT_TRUE(t.contains("CONFIG.Write_Width_A {8}"));
  EXPECT_TRUE(t.contains("CONFIG.Write_Depth_A {1024}"));
  EXPECT_TRUE(t.contains("CONFIG.Operating_Mode_A {READ_FIRST}"));
  EXPECT_TRUE(t.contains("CONFIG.Enable_A {Use_ENA_Pin}"));
  EXPECT_TRUE(t.contains("] [get_ips blk_mem_gen]"));
  EXPECT_TRUE(t.contains("generate_target all [get_ips blk_mem_gen]"));
  EXPECT_TRUE(t.contains("source create_sram_1p_example_ip.tcl"));
}

TEST(MemTcl, Sram2pTclUsesSimpleDualPort) {
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::sram2p(), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.tcl.contains("CONFIG.Memory_Type {Simple_Dual_Port_RAM}"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Read_Width_B {8}"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Enable_A {Use_ENA_Pin}"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Enable_B {Use_ENB_Pin}"));
}

TEST(MemTcl, RomTclLoadsCoeInitialization) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString hexPath = tempHex(dir);
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(memtest::rom(hexPath), r))
      << r.errorText().toStdString();
  EXPECT_TRUE(r.tcl.contains("CONFIG.Memory_Type {ROM}"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Load_Init_File {true}"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Coe_File {rom_example.coe}"));
  EXPECT_TRUE(r.tcl.contains("generate_target all [get_ips blk_mem_gen]"));
  EXPECT_TRUE(r.coeName == "rom_example.coe");
  EXPECT_TRUE(r.hexName == "rom_example.hex");
}

TEST(MemTcl, SdramAndDramEmitControllerGuide) {
  for (const QString& type : {QString("SDRAM"), QString("DRAM")}) {
    mem::MemResult r;
    ASSERT_TRUE(mem::buildFromDesign(memtest::controller(type), r))
        << r.errorText().toStdString();
    EXPECT_TRUE(r.tcl.contains("cannot implement SDRAM/DRAM"));
    EXPECT_TRUE(r.tcl.contains("MIG 7 Series"));
    EXPECT_TRUE(r.tcl.contains("puts \""));
    EXPECT_TRUE(r.tcl.contains("generate_target all"));
    mem::Design d = memtest::controller(type);
    d.settings["mode options"] = "NO_CHANGE";
    ASSERT_TRUE(mem::buildFromDesign(d, r));
    EXPECT_TRUE(r.tcl.contains(type + ":")) << type.toStdString();
  }
}
