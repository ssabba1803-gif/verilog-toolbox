#include "scan/FilelistParser.h"
#include <QTemporaryDir>
#include "TestHarness.h"
#include "r6_util.h"

HV_TEST(HierR6EmptyFolderAndMixedCase) {
  QTemporaryDir tmp;
  const hv::HierarchyResult empty =
      hv::extractHierarchy(r6util::dirConfig(tmp.path()));
  ctx.check(!empty.ok && !empty.fatalError.empty(),
            "empty folder reports fatal error");
  ctx.check(r6util::writeFile(tmp.path(), "top.V",
                              "module top; sub u_s(); endmodule\n"), "top");
  ctx.check(r6util::writeFile(tmp.path(), "sub.SV",
                              "module sub; endmodule\n"), "sub");
  ctx.check(r6util::writeFile(tmp.path(), "defs.VH",
                              "`define W 8\n"), "vh");
  const hv::HierarchyResult r =
      hv::extractHierarchy(r6util::dirConfig(tmp.path()));
  ctx.check(r.ok && r.selectedTop == "top", "mixed case ok");
  ctx.check(hvtest::hasNode(r, "top.u_s"), "mixed case child");
  ctx.check(r.sourceFiles.size() == 2, "2 mixed-case sources");
  ctx.check(r.headerFiles.size() == 1, "1 mixed-case header");
}

HV_TEST(HierR6KoreanSpacePath) {
  QTemporaryDir tmp;
  const QString sub = tmp.path() + "/한글 폴더/공백 폴더";
  ctx.check(r6util::writeFile(sub, "top.sv",
                              "module top; sub u_s(); endmodule\n"), "top");
  ctx.check(r6util::writeFile(sub, "sub.sv",
                              "module sub; endmodule\n"), "sub");
  const hv::HierarchyResult r =
      hv::extractHierarchy(r6util::dirConfig(sub));
  ctx.check(r.ok && r.selectedTop == "top", "korean path ok");
  ctx.check(hvtest::hasNode(r, "top.u_s"), "korean path child");
  ctx.check(hvtest::hasItem(r.usedFiles, "sub.sv"),
            "korean relative used file");
}

HV_TEST(HierR6FilelistTokenCap) {
  QTemporaryDir tmp;
  std::string line;
  for (int i = 0; i < 50000; ++i) { line += "+nowarn "; }
  ctx.check(r6util::writeFile(tmp.path(), "big.f", line), "big.f written");
  hv::FilelistData data;
  std::string err;
  const std::string bigPath = tmp.path().toStdString() + "/big.f";
  ctx.check(hv::parseFilelist(bigPath, data, err),
            "50000 tokens parse without crash");
  std::string huge;
  for (int i = 0; i < 200001; ++i) { huge += "+x "; }
  ctx.check(r6util::writeFile(tmp.path(), "huge.f", huge), "huge.f written");
  hv::FilelistData data2;
  std::string err2;
  const std::string hugePath = tmp.path().toStdString() + "/huge.f";
  ctx.check(!hv::parseFilelist(hugePath, data2, err2),
            "too many tokens rejected");
  ctx.check(err2.find("토큰") != std::string::npos, "token cap message");
}
