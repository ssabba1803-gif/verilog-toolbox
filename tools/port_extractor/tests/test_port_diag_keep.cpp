#include "realworld_util.h"

using namespace rw;

namespace {
int countOf(const ExtractResult& r, Severity sev) {
  int n = 0;
  for (const Diagnostic& d : r.diagnostics) {
    if (d.severity == sev) { ++n; }
  }
  return n;
}
}  // namespace

TEST(PortDiagKeep, SyntaxErrorStillReported) {
  const fs::path dir = freshDir("vpe_diag_syn");
  const std::string bad = writeFile(dir / "bad.v",
      "module bad (input a, output y);\n"
      "  assign y = a\n"
      "endmodule\n");
  ExtractResult r = runOne(bad, dir / "tmp");
  EXPECT_EQ(r.status, "error");
  EXPECT_GT(countOf(r, Severity::Error), 0);
  fs::remove_all(dir);
}

TEST(PortDiagKeep, MissingIncludeStillWarns) {
  const fs::path dir = freshDir("vpe_diag_inc");
  const std::string top = writeFile(dir / "mi.v",
      "`include \"nope.vh\"\n"
      "module mi (input [W-1:0] d, output [W-1:0] q);\n"
      "endmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  EXPECT_EQ(r.status, "warning");
  EXPECT_NE(findDiag(r, "vpe-include-missing"), nullptr);
  EXPECT_GT(countOf(r, Severity::Warning), 0);
  fs::remove_all(dir);
}

TEST(PortDiagKeep, PortWidthErrorStillWarns) {
  const fs::path dir = freshDir("vpe_diag_width");
  const std::string top = writeFile(dir / "pw.v",
      "module pw (input [WIDTH-1:0] d, output [7:0] q);\n"
      "endmodule\n");
  ExtractResult r = runOne(top, dir / "tmp");
  EXPECT_EQ(r.status, "warning");
  EXPECT_GT(countOf(r, Severity::Warning), 0);
  ASSERT_EQ(r.modules.size(), 1u);
  EXPECT_EQ(r.modules[0].ports[0].name, "d");
  EXPECT_FALSE(r.modules[0].ports[0].widthKnown);
  fs::remove_all(dir);
}
