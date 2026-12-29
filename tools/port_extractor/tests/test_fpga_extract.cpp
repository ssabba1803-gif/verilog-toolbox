#include "realworld_util.h"
#include "exporter/ExcelWriter.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {

ExtractResult runFpga(const fs::path& dir, std::string& xlsx) {
  const std::string sub = rw::writeFile(dir / "cam.v",
      "module cam (\n"
      "  input clk,\n"
      "  input rstn,\n"
      "  input PRESETn,\n"
      "`ifndef USE_FPGA\n"
      "  input MS_ctrl,\n"
      "`endif\n"
      "  output [7:0] y,\n"
      "  output dbg_out\n"
      ");\n"
      "endmodule\n");
  const std::string top = rw::writeFile(dir / "top.v",
      "module fpga_top (input clk, input rstn, input PRESETn,\n"
      "  input [7:0] MS_ctrl, output [7:0] y_out);\n"
      "  wire dbg_w;\n"
      "`ifdef USE_FPGA\n"
      "  reg rstn1;\n"
      "  reg PRESETn2;\n"
      "`endif\n"
      "  cam u_cam (\n"
      "    .clk(clk),\n"
      "`ifdef USE_FPGA\n"
      "    .rstn(rstn1),\n"
      "    .PRESETn(PRESETn2),\n"
      "`else\n"
      "    .rstn(rstn),\n"
      "    .PRESETn(PRESETn),\n"
      "`endif\n"
      "`ifndef USE_FPGA\n"
      "    .MS_ctrl(MS_ctrl),\n"
      "`endif\n"
      "    .y(y_out),\n"
      "    .dbg_out(dbg_w)\n"
      "  );\n"
      "  assign dbg_w = 1'b0;\n"
      "endmodule\n");
  ExtractConfig cfg;
  cfg.inputFiles = {sub};
  cfg.allowSvExtension = true;
  cfg.outputDir = pathToUtf8(dir / "out");
  cfg.topFile = top;
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
  xlsx.clear();
  if (r.status != "error") {
    std::string err;
    saveExtractOutputs(cfg, r, "20261230", err);
    xlsx = r.outputs.xlsx;
  }
  return r;
}

const PortInfo* portOf(const ExtractResult& r, const std::string& name) {
  for (const ModuleInfo& m : r.modules) {
    for (const PortInfo& p : m.ports) {
      if (p.name == name) { return &p; }
    }
  }
  return nullptr;
}

}  // namespace

TEST(FpgaExtract, ReverseExtractsUseFpgaColumnAndRoundTrips) {
  if (SlangFrontend().run(FrontendOptions()).parserVersion.find("미연결") !=
      std::string::npos) {
    GTEST_SKIP() << "slang 미연결 빌드";
  }
  const fs::path dir = rw::freshDir("vpe_fpga_extract");
  std::string xlsx;
  ExtractResult r = runFpga(dir, xlsx);
  EXPECT_NE(r.status, "error");
  for (const Diagnostic& d : r.diagnostics) {
    EXPECT_NE(d.severity, Severity::Error) << d.message;
  }
  ASSERT_EQ(r.modules.size(), 1u);
  const PortInfo* clk = portOf(r, "clk");
  const PortInfo* rstn = portOf(r, "rstn");
  const PortInfo* pset = portOf(r, "PRESETn");
  const PortInfo* msc = portOf(r, "MS_ctrl");
  const PortInfo* y = portOf(r, "y");
  ASSERT_NE(clk, nullptr);
  ASSERT_NE(rstn, nullptr);
  ASSERT_NE(pset, nullptr);
  ASSERT_NE(msc, nullptr);
  ASSERT_NE(y, nullptr);
  EXPECT_EQ(clk->useFpga, "clk");          // 같은 넷도 명시 기입
  EXPECT_EQ(rstn->useFpga, "rstn1");       // ifdef/else 넷 변경
  EXPECT_EQ(pset->useFpga, "PRESETn2");
  EXPECT_EQ(msc->useFpga, "NO_PORT");      // 포트 자체 없음
  EXPECT_EQ(y->useFpga, "y_out");
  std::vector<std::string> head;
  std::string err;
  ASSERT_TRUE(readSheetRowN(xlsx, "Ports", 1, 8, head, err)) << err;
  ASSERT_EQ(head.size(), 8u);
  EXPECT_EQ(head[6], "점검");
  EXPECT_EQ(head[7], "USE_FPGA");
  fs::remove_all(dir);
}

TEST(FpgaExtract, UnknownMacroDirectiveIsWarning) {
  const fs::path dir = rw::freshDir("vpe_fpga_macro");
  const std::string mm = rw::writeFile(dir / "m.v",
      "module m (\n"
      "`ifdef WIDE\n"
      "  input [15:0] w,\n"
      "`endif\n"
      "  input a, output y\n"
      ");\nendmodule\n");
  ExtractResult r = rw::runOne(mm, dir / "tmp");
  EXPECT_EQ(r.status, "warning");
  const Diagnostic* hit = rw::findDiag(r, "vpe-macro");
  ASSERT_NE(hit, nullptr);
  EXPECT_NE(hit->message.find("WIDE"), std::string::npos);
  EXPECT_GT(hit->line, 0);
  EXPECT_EQ(hit->severity, Severity::Warning);
  fs::remove_all(dir);
}
