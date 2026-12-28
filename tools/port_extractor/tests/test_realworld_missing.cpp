#include "realworld_util.h"

using namespace rw;

TEST(RealWorld, MissingIncludeKeepsPortsAndReportsDetail) {
  const fs::path dir = freshDir("vpe_rw_inc_miss");
  const std::string top = writeFile(dir / "top.v",
      "`include \"missing_defs.vh\"\n"
      "module top (\n"
      "  input  wire [DATA_W-1:0] din,\n"
      "  output reg  [7:0]        dout\n);\nendmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  EXPECT_EQ(r.status, "warning");
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].ports.size(), 2u);
  EXPECT_EQ(widthOf(r, "dout"), 8);
  const Diagnostic* d = findDiag(r, "vpe-include-missing");
  ASSERT_NE(d, nullptr);
  EXPECT_EQ(d->line, 1);
  EXPECT_NE(d->message.find("missing_defs.vh"), std::string::npos);
  EXPECT_NE(d->fixHint.find("missing_defs.vh"), std::string::npos);
  EXPECT_NE(d->snippet.find("`include"), std::string::npos);
  fs::remove_all(dir);
}
