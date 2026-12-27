#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <vector>
#include "fake_frontend.h"
#include "file_guard/TextFile.h"
#include "pipeline/FolderBatch.h"
#ifdef VPE_HAS_XLSXWRITER
#include "exporter/ExcelWriter.h"
#endif

using namespace vpe;
namespace fs = std::filesystem;

namespace {
fs::path freshDir(const std::string& name) {
  fs::path dir = fs::temp_directory_path() / name;
  fs::remove_all(dir);
  fs::create_directories(dir);
  return dir;
}
std::string writeFile(const fs::path& p, const std::string& text) {
  fs::create_directories(p.parent_path());
  writeAllBytes(p.string(), text);
  return p.string();
}
}  // namespace

TEST(FolderBatch, EmptySelectionIsReported) {
  testutil::FakeFrontend fe;
  ExtractConfig cfg;
  const BatchResult res = extractBatch({}, cfg, fe, "/tmp/vpe_batch_tmp", "S1");
  EXPECT_FALSE(res.ok);
  EXPECT_FALSE(res.error.empty());
}

TEST(FolderBatch, SavesEachXlsxAndSkipsFailures) {
  const fs::path root = freshDir("vpe_folder_batch");
  const std::string v = writeFile(
      root / "top.v", "module top (input clk);\nendmodule\n");
  const std::string sv = writeFile(
      root / "svtop.sv", "module svtop (input a);\nendmodule\n");
  const std::string txt = writeFile(root / "bad.txt", "not verilog\n");
  const std::string dup = writeFile(
      root / "sub" / "top.v", "module top2 (input b);\nendmodule\n");
  const std::string missing = (root / "gone.v").string();
  testutil::FakeFrontend fe;
  fe.result.ok = true;
  fe.result.parserVersion = "fake 1.0";
  RawModule& m = testutil::addModule(fe.result, "top", 1, false);
  m.ports.push_back(testutil::mkPort("clk", "input", 2));
  m.ports.push_back(testutil::mkPort("y", "output", 3));
  ExtractConfig cfg;
  cfg.outputDir = (root / "out").string();
  int ticks = 0;
  const std::vector<std::string> inputs = {v, sv, txt, missing, dup};
  const BatchResult res = extractBatch(
      inputs, cfg, fe, (root / "tmp").string(), "S1",
      [&](int done, int total, const std::string&) {
        ++ticks;
        EXPECT_EQ(total, 5);
        EXPECT_EQ(done, ticks);
      });
  ASSERT_TRUE(res.ok) << res.error;
  EXPECT_EQ(ticks, 5);
#ifdef VPE_HAS_XLSXWRITER
  EXPECT_EQ(res.success, 3);
  EXPECT_EQ(res.failed, 2);
  ASSERT_EQ(res.items.size(), 5u);
  EXPECT_TRUE(res.items[0].ok);
  EXPECT_TRUE(fs::exists(cfg.outputDir + "/top_ports.xlsx"));
  EXPECT_TRUE(fs::exists(cfg.outputDir + "/svtop_ports.xlsx"));
  EXPECT_TRUE(fs::exists(cfg.outputDir + "/top_ports_2.xlsx"));
  std::vector<std::string> row;
  std::string err;
  const std::string first = cfg.outputDir + "/svtop_ports.xlsx";
  if (readPortsSheetRow(first, "Ports", 1, row, err)) {
    ASSERT_EQ(row.size(), 5u);
    EXPECT_EQ(row[0], "Direction");
  }
  EXPECT_FALSE(res.items[2].ok);
  EXPECT_NE(res.items[2].error.find("Verilog(.v)"), std::string::npos);
  EXPECT_FALSE(res.items[3].ok);
  EXPECT_FALSE(res.items[3].error.empty());
  EXPECT_EQ(res.items[4].moduleName, "top");
#else
  EXPECT_EQ(res.failed, 5);
#endif
  fs::remove_all(root);
}
