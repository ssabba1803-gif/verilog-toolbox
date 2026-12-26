#include <gtest/gtest.h>
#include <filesystem>
#include "test_portdiff_util.h"

namespace fs = std::filesystem;

TEST(PortDiffFile, FullFileDiffWithSlang) {
  fs::path base = fs::temp_directory_path() / "vpe_portdiff_test";
  std::error_code ec;
  fs::create_directories(base, ec);
  const std::string oldPath = (base / "old.v").string();
  const std::string newPath = (base / "new.v").string();
  const std::string tempBase = (base / "tmp").string();
  ASSERT_TRUE(pdtest::writeText(oldPath,
      "module top (\n  input clk,\n  input [7:0] din,\n"
      "  output [3:0] dout,\n  output old_port\n);\nendmodule\n"));
  ASSERT_TRUE(pdtest::writeText(newPath,
      "module top (\n  input clk,\n  input [15:0] din,\n"
      "  input [3:0] dout,\n  output new_port\n);\nendmodule\n"));
  const vpe::PortDiffResult d =
      vpe::diffPortFiles(oldPath, newPath, tempBase);
  if (!d.ok && d.error.find("slang") != std::string::npos) {
    GTEST_SKIP() << d.error;
  }
  ASSERT_TRUE(d.ok) << d.error;
  EXPECT_EQ(d.summary.added, 1);
  EXPECT_EQ(d.summary.removed, 1);
  EXPECT_EQ(d.summary.widthChanged, 1);
  EXPECT_EQ(d.summary.directionChanged, 1);
  EXPECT_TRUE(pdtest::hasChange(d, vpe::ChangeKind::WidthChanged, "din",
                                "8", "16"));
  const vpe::PortDiffResult same =
      vpe::diffPortFiles(oldPath, oldPath, tempBase);
  ASSERT_TRUE(same.ok) << same.error;
  EXPECT_EQ(same.summary.total(), 0);
  fs::remove_all(base, ec);
}

TEST(PortDiffFile, MissingFileReportsClearError) {
  const std::string tempBase =
      (fs::temp_directory_path() / "vpe_portdiff_tmp").string();
  const vpe::PortDiffResult d =
      vpe::diffPortFiles("/no/such/old.v", "/no/such/new.v", tempBase);
  EXPECT_FALSE(d.ok);
  EXPECT_NE(d.error.find("이전 파일"), std::string::npos);
  EXPECT_TRUE(d.changes.empty());
}
