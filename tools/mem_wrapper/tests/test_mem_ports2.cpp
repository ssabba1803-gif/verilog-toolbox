#include <gtest/gtest.h>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::hasError;

TEST(MemPorts, DuplicateRoleAndSignal) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  d.rawPorts[1].role = "wea";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "두 번 매핑")) << memtest::errorCauses(r)
                                                 .toStdString();
  d = memtest::sram1p();
  d.rawPorts[1].signal = "we";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "중복됩니다"));
}

TEST(MemPorts, BadDirectionAndBitDepth) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  d.rawPorts[0].direction = "inout";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "inout 방향은 지원하지 않습니다"));
  d = memtest::sram1p();
  d.rawPorts[3].bitDepth = "ten";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "Bit Depth 'ten'"));
  d = memtest::sram1p();
  d.rawPorts[0].signal = "1clk";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "올바른 Verilog 식별자"));
}

TEST(MemPorts, OptionalEnableCanBeOmitted) {
  mem::Design d = memtest::sram1p();
  d.rawPorts.removeAt(1);
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  EXPECT_TRUE(r.verilog.contains(".ena (1'b1)"));
  EXPECT_FALSE(r.verilog.contains("if (en)"));
  EXPECT_TRUE(r.verilog.contains("always @(posedge clk) begin"));
  EXPECT_TRUE(r.tcl.contains("CONFIG.Enable_A {Always_Enabled}"));
}

TEST(MemPorts, EmptyPortSheetRejected) {
  mem::Design d = memtest::sram1p();
  d.rawPorts.clear();
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "포트가 한 개도 없습니다"));
}
