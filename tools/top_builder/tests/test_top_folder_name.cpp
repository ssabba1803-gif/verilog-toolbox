#include <gtest/gtest.h>
#include <QString>
#include <QVariantMap>
#include "parser/TopNameRule.h"
#ifdef TOP_TEST_HAS_GUI
#include "backend/TopAppController.h"
#include "verify_gui_util.h"
#endif

TEST(TopFolderName, FolderNameBecomesDefaultTopName) {
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/rtl/cam_top"),
            QString("cam_top"));
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/rtl/cam_top/"),
            QString("cam_top"));
  EXPECT_EQ(top::defaultTopNameFromFolder("C:\\rtl\\vid_core"),
            QString("vid_core"));
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/My Project"),
            QString("My_Project"));
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/3f_demo"),
            QString("_3f_demo"));
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/a-b.c"),
            QString("a_b_c"));
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/module"),
            QString("module_top"));
  EXPECT_EQ(top::defaultTopNameFromFolder("/work/$sys"),
            QString("_sys"));
  EXPECT_EQ(top::defaultTopNameFromFolder(QString::fromUtf8("/work/탑")),
            QString("top"));
  EXPECT_EQ(top::defaultTopNameFromFolder(""), QString("top"));
}

#ifdef TOP_TEST_HAS_GUI
TEST(TopFolderName, OpenFolderSetsNameAndInforms) {
  vtest::ensureGuiApp();
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic";
  TopAppController ctl;
  ctl.openFolder(dir);
  const QVariantMap ui = ctl.ui();
  EXPECT_EQ(ui.value("topName").toString(), QString("basic"));
  const QString status = ui.value("statusText").toString();
  EXPECT_TRUE(status.contains("불러오기 완료")) << status.toStdString();
  EXPECT_TRUE(status.contains("탑 모듈명 'basic'")) << status.toStdString();
  ctl.setTopName("my_top");
  EXPECT_EQ(ctl.ui().value("topName").toString(), QString("my_top"));
  ctl.rebuild();
  EXPECT_EQ(ctl.ui().value("topName").toString(), QString("my_top"));
}
#endif
