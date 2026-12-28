#include "realworld_util.h"

using namespace rw;

// Windows 한글(비ASCII) 폴더 경로에서도 slang ASCII 무대를 거쳐 추출되는지.
TEST(RealWorld, KoreanFolderPathOnWindows) {
#ifndef _WIN32
  GTEST_SKIP() << "Windows 전용 ASCII 무대(비ASCII 경로) 테스트";
#else
  const fs::path base = freshDir("vpe_rw_kor");
  const fs::path dir = base / L"한글폴더";
  fs::create_directories(dir / L"inc");
  writeFile(dir / L"inc" / L"defs.vh", "`define BUS_W 24\n");
  const std::string top = writeFile(dir / L"top.v",
      "`include \"defs.vh\"\n"
      "module top (input wire [`BUS_W-1:0] bus, output logic y);\n"
      "endmodule\n");
  ExtractResult r = runOne(top, base / L"tmp");
  ASSERT_EQ(r.status, "ok") << r.diagnostics.front().message;
  EXPECT_EQ(widthOf(r, "bus"), 24);
  EXPECT_EQ(r.modules[0].sourceFile.find("top.v") != std::string::npos,
            true);
  fs::remove_all(base);
#endif
}
