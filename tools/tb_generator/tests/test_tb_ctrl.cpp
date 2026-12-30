#include <gtest/gtest.h>
#ifdef TB_TEST_HAS_GUI
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>
#include "backend/TbAppController.h"
#include "tb_gui_util.h"

namespace {
bool writeText(const QString& path, const QString& text) {
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) { return false; }
  return f.write(text.toUtf8()) == text.toUtf8().size();
}
}  // namespace

TEST(TbCtrl, SvExtensionIsAcceptedAndGeneratesTb) {
  tbguittest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString path = tmp.filePath("sv_dut.sv");
  ASSERT_TRUE(writeText(
      path,
      "module sv_dut (\n"
      "  input logic clk, input logic rst_n,\n"
      "  input logic [7:0] d, output logic [7:0] q\n"
      ");\n"
      "  always_ff @(posedge clk or negedge rst_n) begin\n"
      "    if (!rst_n) q <= '0;\n"
      "    else q <= d;\n"
      "  end\n"
      "endmodule\n"));
  TbAppController ctl;
  ctl.openFile(path);
  const QVariantMap ui = ctl.ui();
  EXPECT_TRUE(ui.value("hasFile").toBool())
      << ui.value("errorText").toString().toStdString();
  EXPECT_EQ(ui.value("moduleName").toString(), QString("sv_dut"));
  EXPECT_TRUE(ui.value("codeReady").toBool());
  EXPECT_TRUE(ui.value("codeText").toString().contains("module tb_sv_dut;"));
}

TEST(TbCtrl, BadOpenClearsStaleDesignAndShowsError) {
  tbguittest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString good =
      QString::fromUtf8(TB_FIXTURE_DIR) + "/sample_dut.v";
  ASSERT_TRUE(QFile::copy(good, tmp.filePath("sample_dut.v")));
  TbAppController ctl;
  ctl.openFile(tmp.filePath("sample_dut.v"));
  EXPECT_TRUE(ctl.ui().value("hasFile").toBool());
  const QString note = tmp.filePath("note.txt");
  ASSERT_TRUE(writeText(note, "not verilog"));
  ctl.openFile(note);
  const QVariantMap bad = ctl.ui();
  EXPECT_FALSE(bad.value("hasFile").toBool());
  EXPECT_FALSE(bad.value("codeReady").toBool());
  EXPECT_TRUE(bad.value("codeText").toString().isEmpty());
  EXPECT_TRUE(bad.value("errorText").toString().contains("[설정 확인]"));
  ctl.openFile(tmp.filePath("sample_dut.v"));
  EXPECT_TRUE(ctl.ui().value("hasFile").toBool());
}

TEST(TbCtrl, MissingPathAndDirectoryGiveThreeStepError) {
  tbguittest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  TbAppController ctl;
  ctl.openFile(tmp.path());
  EXPECT_FALSE(ctl.ui().value("hasFile").toBool());
  EXPECT_TRUE(ctl.ui().value("errorText").toString()
                  .contains("[PC 환경 확인]"));
  ctl.openFile(tmp.filePath("missing.v"));
  EXPECT_TRUE(ctl.ui().value("errorText").toString()
                  .contains("[PC 환경 확인]"));
}
#endif
