#include <gtest/gtest.h>
#ifdef TB_TEST_HAS_GUI
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>
#include "backend/TbAppController.h"
#include "tb_gui_util.h"

// 생성·저장 완료/실패를 파일명·경로가 담긴 토스트로 알린다(serial 증가).
TEST(TbNotice, GenerateAndSaveAnnounceFileAndPath) {
  tbguittest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString src = QString::fromUtf8(TB_FIXTURE_DIR) + "/sample_dut.v";
  ASSERT_TRUE(QFile::copy(src, tmp.filePath("sample_dut.v")));
  const QString input = tmp.filePath("sample_dut.v");
  const QString dir = QFileInfo(input).absolutePath();
  TbAppController ctl;
  ctl.openFile(input);
  QVariantMap ui = ctl.ui();
  const int serial0 = ui.value("toastSerial").toInt();
  EXPECT_GT(serial0, 0);
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("생성 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("tb_sample_dut.v"));
  EXPECT_TRUE(ui.value("toastText").toString().contains(dir));

  const QString out = tmp.filePath("out_tb.v");
  ctl.saveTestbench(out);
  ui = ctl.ui();
  const int serial1 = ui.value("toastSerial").toInt();
  EXPECT_GT(serial1, serial0);
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("저장 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("out_tb.v"));
  EXPECT_TRUE(ui.value("toastText").toString().contains(dir));

  ctl.saveTestbench(QString());
  ui = ctl.ui();
  EXPECT_FALSE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("저장 실패")));
  EXPECT_GT(ui.value("toastSerial").toInt(), serial1);

  ctl.openFile(tmp.filePath("missing.v"));
  ui = ctl.ui();
  EXPECT_FALSE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("생성 실패")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("missing.v"));
}
#endif
