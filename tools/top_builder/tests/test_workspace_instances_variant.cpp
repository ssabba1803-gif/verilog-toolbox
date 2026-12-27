#include <gtest/gtest.h>
#include "WorkspaceInstances.h"

TEST(WorkspaceInstances, VariantRoundTripAndClamp) {
  QVariantMap m;
  m.insert("file", "su1_a.xlsx");
  m.insert("count", 99);
  m.insert("names", QStringList{"mon_a", ""});
  m.insert("autoNumber", true);
  m.insert("shareClockReset", false);
  const QVector<toolbox::TopInstanceEntry> back =
      toolbox::topInstancesFromVariant({m, QVariantMap()});
  ASSERT_EQ(back.size(), 1);
  EXPECT_EQ(back.first().count, toolbox::kMaxTopInstances);
  EXPECT_EQ(back.first().names.size(), 2);
  EXPECT_TRUE(back.first().autoNumber);
  EXPECT_FALSE(back.first().shareClockReset);
  const QVariantList again = toolbox::topInstancesToVariant(back);
  ASSERT_EQ(again.size(), 1);
  EXPECT_EQ(again.first().toMap().value("file").toString(),
            QString("su1_a.xlsx"));
}
