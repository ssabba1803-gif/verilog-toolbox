#include "realworld_util.h"

using namespace rw;

TEST(RealWorld, IncludeSameDirResolvesMacroWidth) {
  const fs::path dir = freshDir("vpe_rw_inc_same");
  writeFile(dir / "defs.vh", "// 폭 정의\n`define DATA_W 32\n");
  const std::string top = writeFile(dir / "top.v",
      "`include \"defs.vh\"\n"
      "module top #(parameter WIDTH = `DATA_W) (\n"
      "  input logic [WIDTH-1:0] din,\n"
      "  output logic [7:0] dout\n);\nendmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(widthOf(r, "din"), 32);
  EXPECT_EQ(widthOf(r, "dout"), 8);
  fs::remove_all(dir);
}

TEST(RealWorld, IncludeInIncSubdirResolves) {
  const fs::path dir = freshDir("vpe_rw_inc_sub");
  writeFile(dir / "inc" / "widths.svh", "`define BUS_W 16\n");
  const std::string top = writeFile(dir / "rtl" / "top.v",
      "`include \"widths.svh\"\n"
      "module top (input wire [`BUS_W-1:0] bus, output logic y);\n"
      "endmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(widthOf(r, "bus"), 16);
  EXPECT_EQ(widthOf(r, "y"), 1);
  fs::remove_all(dir);
}
