#include <gtest/gtest.h>
#include <QSettings>
#include <QStringList>
#include <QTemporaryDir>
#include <QVariant>
#include "../../../shell/ToolRegistry.h"
#include "../../../shell/ToolSetup.h"

namespace {
QStringList idsOf(const QVariantList& list) {
  QStringList out;
  for (const QVariant& v : list) { out << v.toMap().value("id").toString(); }
  return out;
}
QStringList ids(const ToolRegistry& reg) { return idsOf(reg.tools()); }
QStringList titlesOf(const QVariantList& list) {
  QStringList out;
  for (const QVariant& v : list) { out << v.toMap().value("title").toString(); }
  return out;
}
}  // namespace

TEST(SidebarOrder, DefaultSidebarFiveToolsSignalTracerNested) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  QSettings store(tmp.filePath("settings.ini"), QSettings::IniFormat);
  ToolRegistry reg(&store);
  registerAllTools(reg);
  // 사이드바 최상위 메뉴는 5개, Signal Tracer는 Hier Tree에서 들어가는 숨은 화면.
  EXPECT_EQ(idsOf(reg.sidebarTools()),
            (QStringList{"port_extractor", "top_builder", "tb_generator",
                         "stub_gen", "hierarchy_extractor"}));
  EXPECT_EQ(titlesOf(reg.sidebarTools()),
            (QStringList{"Port Ext", "Top Gen", "TB Gen", "Stub Gen",
                         "Hier Tree"}));
  // ToolHost(--popup signal_tracer 포함)는 계속 Signal Tracer 화면을 찾는다.
  EXPECT_EQ(ids(reg), (QStringList{"port_extractor", "top_builder",
                                   "tb_generator", "stub_gen",
                                   "hierarchy_extractor", "signal_tracer"}));
  const QVariantMap st = reg.tools().last().toMap();
  EXPECT_FALSE(st.value("sidebar").toBool());
  EXPECT_EQ(st.value("qmlUrl").toString(),
            QStringLiteral("qrc:/qt/qml/StUi/StPage.qml"));
  EXPECT_TRUE(reg.sidebarTools().first().toMap().value("sidebar").toBool());
}

// 예전 설정(sidebar/order)에 남은 signal_tracer 항목은 무시하고 순서만 잇는다.
TEST(SidebarOrder, OldSavedSignalTracerIdIgnored) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  QSettings store(tmp.filePath("settings.ini"), QSettings::IniFormat);
  store.setValue("sidebar/order",
                 QStringList{"signal_tracer", "top_builder", "port_extractor"});
  ToolRegistry reg(&store);
  registerAllTools(reg);
  EXPECT_EQ(idsOf(reg.sidebarTools()),
            (QStringList{"top_builder", "port_extractor", "tb_generator",
                         "stub_gen", "hierarchy_extractor"}));
  EXPECT_EQ(ids(reg).last(), QStringLiteral("signal_tracer"));
  // 숨은 화면은 순서 이동 대상(사이드바 인덱스)이 아니다.
  reg.moveUp(1);
  EXPECT_EQ(idsOf(reg.sidebarTools()).first(),
            QStringLiteral("port_extractor"));
  EXPECT_EQ(ids(reg).last(), QStringLiteral("signal_tracer"));
}
