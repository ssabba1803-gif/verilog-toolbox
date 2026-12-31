#include <gtest/gtest.h>
#ifdef HIER_TEST_HAS_GUI
#include <QElapsedTimer>
#include <QFileInfo>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>
#include "backend/HierAppController.h"
#include "hier_qml_util.h"

namespace {

bool waitToast(HierAppController& ctl, int serial, int limitMs) {
  QElapsedTimer t;
  t.start();
  while (t.elapsed() < limitMs) {
    QTest::qWait(50);
    if (ctl.ui().value("toastSerial").toInt() > serial) { return true; }
  }
  return false;
}

}  // namespace

// 추출 완료와 Excel·트리·문법검사 저장 완료/실패를 파일명·경로 토스트로 알린다.
TEST(HierNotice, ExtractAndSavesAnnounceFileAndPath) {
  hiertest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  ASSERT_TRUE(hiertest::makeFixture(tmp.path()));
  HierAppController ctl;
  ctl.openFolder(tmp.path());
  QTest::qWait(150);
  hiertest::waitLoad(ctl);
  QVariantMap ui = ctl.ui();
  EXPECT_GT(ui.value("toastSerial").toInt(), 0);
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("추출 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains(tmp.path()));
  ctl.selectTop(QStringLiteral("top"));
  int serial = ctl.ui().value("toastSerial").toInt();
  ASSERT_TRUE(waitToast(ctl, serial, 20000));
  ui = ctl.ui();
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("추출 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("인스턴스"));

  const QString xlsx = tmp.filePath("hier_out.xlsx");
  ctl.saveExcel(xlsx);
  ui = ctl.ui();
  serial = ui.value("toastSerial").toInt();
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("저장 완료")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("hier_out.xlsx"));
  EXPECT_TRUE(ui.value("toastText").toString().contains(tmp.path()));

  ctl.saveTreeTxt(tmp.filePath("hier_tree.txt"));
  ui = ctl.ui();
  EXPECT_GT(ui.value("toastSerial").toInt(), serial);
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString().contains("hier_tree.txt"));

  ctl.saveSyntaxTxt(tmp.filePath("hier_syn.txt"));
  ui = ctl.ui();
  EXPECT_TRUE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString().contains("hier_syn.txt"));

  ctl.saveExcel(tmp.filePath("no_such_dir/hier_out.xlsx"));
  ui = ctl.ui();
  EXPECT_FALSE(ui.value("toastOk").toBool());
  EXPECT_TRUE(ui.value("toastText").toString()
                  .startsWith(QStringLiteral("저장 실패")));
  EXPECT_TRUE(ui.value("toastText").toString().contains("hier_out.xlsx"));
}
#endif
