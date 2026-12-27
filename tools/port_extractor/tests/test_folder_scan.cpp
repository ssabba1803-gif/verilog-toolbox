#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include "file_guard/TextFile.h"
#include "pipeline/FolderScan.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
fs::path freshDir(const std::string& name) {
  fs::path dir = fs::temp_directory_path() / name;
  fs::remove_all(dir);
  fs::create_directories(dir);
  return dir;
}
void writeText(const fs::path& p, const std::string& text) {
  fs::create_directories(p.parent_path());
  writeAllBytes(p.string(), text);
}
}  // namespace

TEST(FolderScan, ClassifiesRecognizedAndIgnored) {
  const fs::path root = freshDir("vpe_folder_scan");
  writeText(root / "a.v", "module a; endmodule\n");
  writeText(root / "b.sv", "module b; endmodule\n");
  writeText(root / "notes.txt", "hi\n");
  writeText(root / "sub" / "c.V", "module c; endmodule\n");
  writeText(root / "sub" / "data.xlsx", "x\n");
  writeText(root / "sub" / ".hidden" / "h.v", "module h; endmodule\n");
  const FolderScan scan = scanVerilogFolder(root.string());
  ASSERT_TRUE(scan.ok) << scan.error;
  EXPECT_EQ(scan.recognized, 3);
  EXPECT_EQ(scan.ignored, 2);
  ASSERT_EQ(scan.entries.size(), 5u);
  EXPECT_TRUE(scan.entries[0].recognized);
  EXPECT_EQ(scan.entries[0].relPath, "a.v");
  EXPECT_TRUE(scan.entries[1].recognized);
  EXPECT_TRUE(scan.entries[2].recognized);
  EXPECT_EQ(scan.entries[2].relPath, "sub/c.V");
  EXPECT_FALSE(scan.entries[3].recognized);
  EXPECT_NE(scan.entries[3].reason.find(".txt"), std::string::npos);
  EXPECT_FALSE(scan.entries[4].recognized);
  EXPECT_TRUE(isVerilogSourceName("x.SV"));
  EXPECT_FALSE(isVerilogSourceName("x.vh"));
  fs::remove_all(root);
}

TEST(FolderScan, MissingFolderReportsError) {
  const FolderScan scan = scanVerilogFolder("/no/such/vpe_folder");
  EXPECT_FALSE(scan.ok);
  EXPECT_FALSE(scan.error.empty());
  EXPECT_TRUE(scan.entries.empty());
}
