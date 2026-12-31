#include <gtest/gtest.h>
#include <filesystem>
#include "file_guard/TextFile.h"
#include "reader/InputPreparer.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
fs::path freshInputDir(const std::string& name) {
  fs::path dir = fs::temp_directory_path() / name;
  fs::remove_all(dir);
  fs::create_directories(dir);
  return dir;
}
}  // namespace

TEST(InputPreparer, Utf8SingleVerilogUsesNoTempDir) {
  fs::path dir = freshInputDir("vpe_input_test");
  std::string path = (dir / "top.v").string();
  writeAllBytes(path, "module top; endmodule\n");
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  PreparedInputs prep = prepareInputs(cfg, (dir / "tmp").string());
  EXPECT_TRUE(prep.ok);
  ASSERT_EQ(prep.utf8Files.size(), 1u);
  EXPECT_EQ(prep.utf8Files[0], path);
  EXPECT_TRUE(prep.tempDir.empty());
  EXPECT_FALSE(fs::exists(dir / "tmp"));
  cleanupPrepared(prep);
  fs::remove_all(dir);
}

TEST(InputPreparer, RejectsNonVerilogAndMultipleFiles) {
  fs::path dir = freshInputDir("vpe_input_test2");
  std::string sv = (dir / "top.sv").string();
  writeAllBytes(sv, "module top; endmodule\n");
  ExtractConfig cfg;
  cfg.inputFiles = {sv};
  PreparedInputs prep = prepareInputs(cfg, (dir / "tmp").string());
  EXPECT_FALSE(prep.ok);
  ASSERT_FALSE(prep.diagnostics.empty());
  EXPECT_NE(prep.diagnostics[0].message.find("Verilog(.v)"),
            std::string::npos);
  std::string f = (dir / "list.f").string();
  writeAllBytes(f, "top.v\n");
  cfg.inputFiles = {f};
  PreparedInputs prep2 = prepareInputs(cfg, (dir / "tmp").string());
  EXPECT_FALSE(prep2.ok);
  std::string v = (dir / "ok.v").string();
  writeAllBytes(v, "module ok; endmodule\n");
  cfg.inputFiles = {v, v};
  PreparedInputs prep3 = prepareInputs(cfg, (dir / "tmp").string());
  EXPECT_FALSE(prep3.ok);
  fs::remove_all(dir);
}

TEST(InputPreparer, Cp949CreatesTempCopyAndCleansIt) {
  fs::path dir = freshInputDir("vpe_input_test3");
  std::string raw = "// ";
  raw.push_back(static_cast<char>(0xC7));
  raw.push_back(static_cast<char>(0xD1));
  raw += "\nmodule top; endmodule\n";
  std::string path = (dir / "cp949.v").string();
  writeAllBytes(path, raw);
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  PreparedInputs prep = prepareInputs(cfg, (dir / "tmp").string());
  ASSERT_TRUE(prep.ok);
  ASSERT_EQ(prep.utf8Files.size(), 1u);
  EXPECT_NE(prep.utf8Files[0], path);
  EXPECT_FALSE(prep.tempDir.empty());
  EXPECT_TRUE(fs::exists(prep.utf8Files[0]));
  std::string converted;
  ASSERT_TRUE(readAllBytes(prep.utf8Files[0], converted));
  EXPECT_NE(converted.find("module top"), std::string::npos);
  // CP949 0xC7D1('한')이 UTF-8로 실제 보존되고 '?'로 치환되지 않아야 한다.
  EXPECT_NE(converted.find("\xED\x95\x9C"), std::string::npos)
      << converted;
  EXPECT_EQ(converted.find('?'), std::string::npos);
  std::string tempDir = prep.tempDir;
  cleanupPrepared(prep);
  EXPECT_FALSE(fs::exists(tempDir));
  fs::remove_all(dir);
}

TEST(InputPreparer, OversizedSourceGivesTooLargeDiagnostic) {
  fs::path dir = freshInputDir("vpe_input_big");
  const std::string path = (dir / "huge.v").string();
  writeAllBytes(path, "module huge; endmodule\n");
  fs::resize_file(path, kMaxSourceBytes + 1);
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  PreparedInputs prep = prepareInputs(cfg, (dir / "tmp").string());
  EXPECT_FALSE(prep.ok);
  ASSERT_FALSE(prep.diagnostics.empty());
  EXPECT_EQ(prep.diagnostics[0].code, "vpe-file-too-large");
  EXPECT_NE(prep.diagnostics[0].message.find("64 MiB"), std::string::npos);
  EXPECT_NE(prep.diagnostics[0].fixHint.find("64 MiB"), std::string::npos);
  fs::remove_all(dir);
}
