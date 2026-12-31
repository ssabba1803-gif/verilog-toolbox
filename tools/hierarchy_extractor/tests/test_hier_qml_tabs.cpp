#include <gtest/gtest.h>
#ifdef HIER_TEST_HAS_GUI
#include <QQuickItem>
#include <QQuickWindow>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QTemporaryDir>
#include <QUrl>
#include <memory>
#include "backend/HierAppController.h"
#include "hier_qml_util.h"

namespace {

void expectTab(QQuickWindow* win, QQuickItem* root, QQuickItem* preview,
               const char* name, int want) {
  QQuickItem* btn = hiertest::byName(root, QString::fromLatin1(name));
  ASSERT_NE(btn, nullptr) << name;
  ASSERT_TRUE(btn->isVisible()) << name;
  hiertest::clickItem(win, btn);
  EXPECT_EQ(preview->property("tabIndex").toInt(), want) << name;
}

}  // namespace

// 사용자 보고: 미연결 파일 탭에서 트리 보기로 전환이 안 되고 스크롤이 없다.
TEST(HierQmlTabs, TabsSwitchInAnyOrderAndScroll) {
  hiertest::ensureGuiApp();
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  ASSERT_TRUE(hiertest::makeFixture(tmp.path()));
  HierAppController ctl;
  ctl.openFolder(tmp.path());
  QTest::qWait(150);
  hiertest::waitLoad(ctl);
  ctl.selectTop(QStringLiteral("top"));
  QTest::qWait(150);
  hiertest::waitLoad(ctl);
  QTest::qWait(150);
  ASSERT_EQ(ctl.ui().value("unconnectedCount").toInt(), 60);
  QQmlEngine engine;
  const char* ctxName = "hierExtractor";  // 셸과 같은 컨텍스트 이름
  engine.rootContext()->setContextProperty(ctxName, &ctl);
  QQmlComponent comp(&engine, QUrl("qrc:/qt/qml/HierUi/HierPage.qml"));
  std::unique_ptr<QObject> obj(comp.create());
  ASSERT_NE(obj.get(), nullptr);
  QQuickItem* root = qobject_cast<QQuickItem*>(obj.get());
  ASSERT_NE(root, nullptr);
  QQuickWindow win;
  win.resize(1000, 700);
  root->setParentItem(win.contentItem());
  root->setSize(QSizeF(1000, 700));
  win.show();
  ASSERT_TRUE(QTest::qWaitForWindowExposed(&win));
  QTest::qWait(200);
  QQuickItem* preview = hiertest::previewItem(root);
  ASSERT_NE(preview, nullptr);
  // 폴더 열기만 둔다: 파일/파일목록 버튼 없음.
  EXPECT_NE(hiertest::byName(root, "hierFolderButton"), nullptr);
  EXPECT_EQ(hiertest::byName(root, "hierFilesButton"), nullptr);
  EXPECT_EQ(hiertest::byName(root, "hierFilelistButton"), nullptr);
  // 문법 검사 전에는 3탭(문법 검사 탭은 숨김).
  QQuickItem* syntax = hiertest::byName(root, "hierTabSyntax");
  ASSERT_NE(syntax, nullptr);
  EXPECT_FALSE(syntax->isVisible());
  // 어느 순서로 눌러도 즉시 그 탭으로 바뀐다.
  expectTab(&win, root, preview, "hierTabUnconnected", 2);
  expectTab(&win, root, preview, "hierTabTree", 0);
  expectTab(&win, root, preview, "hierTabSummary", 1);
  expectTab(&win, root, preview, "hierTabUnconnected", 2);
  expectTab(&win, root, preview, "hierTabSummary", 1);
  expectTab(&win, root, preview, "hierTabTree", 0);
  expectTab(&win, root, preview, "hierTabUnconnected", 2);
  // 미연결 파일 창: 넘치면 스크롤바가 보이고 휠로 내려간다.
  QQuickItem* flick = hiertest::visibleFlickable(root);
  ASSERT_NE(flick, nullptr);
  EXPECT_GT(flick->property("contentHeight").toDouble(), flick->height());
  hiertest::wheelDown(&win, flick, 3);
  EXPECT_GT(flick->property("contentY").toDouble(), 0.0);
  QQuickItem* bar = hiertest::visibleScrollBar(root);
  ASSERT_NE(bar, nullptr);
  EXPECT_LT(bar->property("size").toDouble(), 1.0);
  QQuickItem* thumb = hiertest::scrollThumb(bar);
  ASSERT_NE(thumb, nullptr);
  EXPECT_GT(thumb->opacity(), 0.5) << "스크롤바 손잡이가 보여야 한다";
  // 트리로 돌아오면 트리 목록이 그대로 보인다.
  expectTab(&win, root, preview, "hierTabTree", 0);
  QQuickItem* tree = hiertest::visibleFlickable(root);
  ASSERT_NE(tree, nullptr);
  EXPECT_GE(tree->property("count").toInt(), 2);
  // 문법 검사 뒤 4번째 탭이 나타나고 오가도 유지된다.
  ctl.saveSyntaxTxt(tmp.path() + "/syntax.txt");
  QTest::qWait(300);
  EXPECT_TRUE(syntax->isVisible());
  expectTab(&win, root, preview, "hierTabSyntax", 3);
  expectTab(&win, root, preview, "hierTabUnconnected", 2);
  expectTab(&win, root, preview, "hierTabTree", 0);
}
#endif
