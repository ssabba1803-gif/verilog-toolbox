#include <gtest/gtest.h>
#ifdef STUB_TEST_HAS_GUI
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <QTemporaryDir>
#include <QVariantList>
#include <QVariantMap>
#include "backend/StubAppController.h"
#include "stub_gui_util.h"
#include "stub_test_util.h"

namespace {
bool copyFixture(QTemporaryDir& tmp, const QString& name) {
  const QString src = QString::fromUtf8(STUB_FIXTURE_DIR) + "/" + name;
  return QFile::copy(src, tmp.filePath(name));
}
QString readAll(const QString& path) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(f.readAll());
}
QString outputField(const QVariantMap& ui, const QString& port,
                    const QString& key) {
  for (const QVariant& v : ui.value("outputs").toList()) {
    const QVariantMap m = v.toMap();
    if (m.value("name").toString() == port) {
      return m.value(key).toString();
    }
  }
  return QString();
}
}  // namespace

TEST(StubCtrl, OpenAndRunSavesStubBesideSource) {
  stubtest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  ASSERT_TRUE(copyFixture(tmp, "video_apb.v"));
  const QString orig = tmp.filePath("video_apb.v");
  const QString origText = readAll(orig);
  StubAppController ctl;
  ctl.openFile(orig);
  const QVariantMap ui = ctl.ui();
  EXPECT_TRUE(ui.value("hasFile").toBool());
  EXPECT_EQ(ui.value("moduleName").toString(), QString("video_apb"));
  EXPECT_EQ(ui.value("clockName").toString(), QString("clk"));
  EXPECT_EQ(ui.value("resetName").toString(), QString("rst_n"));
  EXPECT_TRUE(ui.value("apbDetected").toBool());
  EXPECT_EQ(ui.value("outputs").toList().size(), 7);
  const QString code = ui.value("codeText").toString();
  EXPECT_TRUE(code.contains("assign pready = 1'b1;"));
  ctl.run();
  const QString stub = tmp.filePath("video_apb_stub.v");
  ASSERT_TRUE(QFileInfo::exists(stub));
  EXPECT_EQ(readAll(stub), code);
  EXPECT_EQ(readAll(orig), origText);
}

TEST(StubCtrl, ManualOverridesRegenerateCode) {
  stubtest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  ASSERT_TRUE(copyFixture(tmp, "video_apb.v"));
  StubAppController ctl;
  ctl.openFile(tmp.filePath("video_apb.v"));
  ctl.setOutputMode("data_o", "zero");
  EXPECT_EQ(outputField(ctl.ui(), "data_o", "mode"), QString("zero"));
  EXPECT_FALSE(ctl.ui().value("codeText").toString()
                   .contains("data_o_q"));
  ctl.setOutputMode("data_o", "ff");
  EXPECT_EQ(outputField(ctl.ui(), "data_o", "mode"), QString("ff"));
  EXPECT_EQ(outputField(ctl.ui(), "data_o", "sourceInput"),
            QString("data_i"));
  EXPECT_TRUE(ctl.ui().value("codeText").toString()
                  .contains("data_o_q <= data_i;"));
  ctl.setOutputInput("data_o", "rgb_i");
  EXPECT_TRUE(ctl.ui().value("codeText").toString()
                  .contains("data_o_q <= rgb_i;"));
  ctl.setOutputMode("data_o", "direct");
  EXPECT_TRUE(ctl.ui().value("codeText").toString()
                  .contains("assign data_o = rgb_i;"));
  ctl.setOutputMode("pready", "zero");
  EXPECT_TRUE(ctl.ui().value("codeText").toString()
                  .contains("assign pready = 1'b0;"));
  ctl.setClockName("psel");
  EXPECT_TRUE(ctl.ui().value("codeText").toString()
                  .contains("posedge psel"));
  ctl.setClockName("ghost");
  EXPECT_EQ(ctl.ui().value("clockName").toString(), QString("psel"));
  ctl.setResetName("");
  EXPECT_FALSE(ctl.ui().value("codeText").toString()
                   .contains("negedge rst_n"));
  ctl.setResetName("rst_n");
  EXPECT_TRUE(ctl.ui().value("codeText").toString()
                  .contains("negedge rst_n"));
  ctl.setOutputMode("data_o", "bogus");
  EXPECT_EQ(outputField(ctl.ui(), "data_o", "mode"), QString("direct"));
}

TEST(StubCtrl, SaveAsAndRefuseOriginalPath) {
  stubtest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  ASSERT_TRUE(copyFixture(tmp, "simple_comb.v"));
  const QString orig = tmp.filePath("simple_comb.v");
  const QString origText = readAll(orig);
  StubAppController ctl;
  ctl.openFile(orig);
  const QString custom = tmp.filePath("custom_stub.v");
  ctl.saveStub(custom);
  ASSERT_TRUE(QFileInfo::exists(custom));
  EXPECT_TRUE(readAll(custom).contains("assign y = 1'b0;"));
  ctl.saveStub(orig);
  EXPECT_EQ(readAll(orig), origText);
  EXPECT_FALSE(ctl.ui().value("errorText").toString().isEmpty());
}

TEST(StubCtrl, MissingFileShowsThreeStepError) {
  stubtest::ensureGuiApp();
  StubAppController ctl;
  ctl.openFile("/no/such/file.v");
  EXPECT_FALSE(ctl.ui().value("hasFile").toBool());
  EXPECT_TRUE(ctl.ui().value("errorText").toString()
              .contains("[PC 환경 확인]"));
}
#endif
