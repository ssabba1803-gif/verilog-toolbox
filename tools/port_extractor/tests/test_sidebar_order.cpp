#include <gtest/gtest.h>
#include <QSettings>
#include <QStringList>
#include <QTemporaryDir>
#include <QVariant>
#include "../../../shell/ToolRegistry.h"
#include "../../../shell/ToolSetup.h"

namespace {
void addAll(ToolRegistry& reg) {
  reg.add("a", "Tool A", "sub", "qrc:/a.qml");
  reg.add("b", "Tool B", "sub", "qrc:/b.qml");
  reg.add("c", "Tool C", "sub", "qrc:/c.qml");
  reg.add("d", "Tool D", "sub", "qrc:/d.qml");
}
QStringList ids(const ToolRegistry& reg) {
  QStringList out;
  for (const QVariant& v : reg.tools()) {
    out << v.toMap().value("id").toString();
  }
  return out;
}
}  // namespace

TEST(SidebarOrder, MergeKeepsSavedIgnoresUnknownAppendsNew) {
  const QStringList merged = ToolRegistry::mergeOrder(
      {"a", "b", "c", "d"}, {"c", "a", "unknown", "c"});
  EXPECT_EQ(merged, (QStringList{"c", "a", "b", "d"}));
  EXPECT_EQ(ToolRegistry::mergeOrder({"a", "b"}, {}),
            (QStringList{"a", "b"}));
}

TEST(SidebarOrder, MovePersistsAndRestores) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString file = tmp.filePath("settings.ini");
  {
    QSettings store(file, QSettings::IniFormat);
    ToolRegistry reg(&store);
    addAll(reg);
    EXPECT_FALSE(reg.customOrder());
    reg.moveUp(3);  // d -> a, b, d, c
    EXPECT_EQ(ids(reg), (QStringList{"a", "b", "d", "c"}));
    reg.moveUp(0);
    reg.moveDown(3);
    EXPECT_EQ(ids(reg), (QStringList{"a", "b", "d", "c"}));
    EXPECT_TRUE(reg.customOrder());
    store.sync();
  }
  QSettings store2(file, QSettings::IniFormat);
  ToolRegistry reg2(&store2);
  addAll(reg2);
  EXPECT_EQ(ids(reg2), (QStringList{"a", "b", "d", "c"}));
  EXPECT_TRUE(reg2.customOrder());
}

TEST(SidebarOrder, UnknownSavedIdIgnored) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  QSettings store(tmp.filePath("settings.ini"), QSettings::IniFormat);
  store.setValue("sidebar/order", QStringList{"ghost", "d", "a"});
  ToolRegistry reg(&store);
  addAll(reg);
  EXPECT_EQ(ids(reg), (QStringList{"d", "a", "b", "c"}));
}

TEST(SidebarOrder, ResetRestoresDefaultAndNewToolMerges) {
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString file = tmp.filePath("settings.ini");
  {
    QSettings store(file, QSettings::IniFormat);
    ToolRegistry reg(&store);
    addAll(reg);
    reg.moveDown(0);  // b, a, c, d
    reg.resetOrder();
    EXPECT_EQ(ids(reg), (QStringList{"a", "b", "c", "d"}));
    EXPECT_FALSE(reg.customOrder());
    reg.moveUp(2);  // a, c, b, d
    store.sync();
  }
  QSettings store2(file, QSettings::IniFormat);
  ToolRegistry reg2(&store2);
  addAll(reg2);
  reg2.add("e", "Tool E", "sub", "qrc:/e.qml");
  EXPECT_EQ(ids(reg2), (QStringList{"a", "c", "b", "d", "e"}));
}
