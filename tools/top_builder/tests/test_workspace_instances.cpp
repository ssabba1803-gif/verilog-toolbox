#include <gtest/gtest.h>
#include <QJsonObject>
#include "WorkspaceState.h"

TEST(WorkspaceInstances, RoundTripKeepsInstanceEntries) {
  toolbox::WorkspaceState s;
  s.topFolder = "/work/rtl/su_folder";
  s.topName = "soc_top";
  toolbox::TopInstanceEntry a;
  a.file = "su1_fifo.xlsx";
  a.count = 3;
  a.names = {"fifo_a", "", "fifo_c"};
  a.autoNumber = true;
  a.shareClockReset = true;
  toolbox::TopInstanceEntry b;
  b.file = "su2_mon.xlsx";
  b.count = 2;
  b.shareClockReset = false;
  s.topInstances = {a, b};
  const QByteArray json = toolbox::workspaceToJson(s);
  EXPECT_TRUE(json.contains("\"instances\": ["));
  EXPECT_TRUE(json.contains("\"file\": \"su1_fifo.xlsx\""));
  EXPECT_TRUE(json.contains("\"autoNumber\": true"));
  toolbox::WorkspaceState back;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(json, back, error))
      << error.toStdString();
  ASSERT_EQ(back.topInstances.size(), 2);
  EXPECT_EQ(back.topInstances.at(0).file, QString("su1_fifo.xlsx"));
  EXPECT_EQ(back.topInstances.at(0).count, 3);
  EXPECT_EQ(back.topInstances.at(0).names,
            (QStringList{"fifo_a", "", "fifo_c"}));
  EXPECT_TRUE(back.topInstances.at(0).autoNumber);
  EXPECT_EQ(back.topInstances.at(1).file, QString("su2_mon.xlsx"));
  EXPECT_EQ(back.topInstances.at(1).count, 2);
  EXPECT_TRUE(back.topInstances.at(1).names.isEmpty());
  EXPECT_FALSE(back.topInstances.at(1).shareClockReset);
}

TEST(WorkspaceInstances, OldJsonWithoutInstancesLoadsEmpty) {
  const QByteArray old =
      "{\"version\":1,\"topBuilder\":{\"folderPath\":\"/a\","
      "\"topName\":\"top\"},\"apbReg\":{},\"portExtractor\":{}}";
  toolbox::WorkspaceState out;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(old, out, error))
      << error.toStdString();
  EXPECT_EQ(out.topName, QString("top"));
  EXPECT_TRUE(out.topInstances.isEmpty());
}

TEST(WorkspaceInstances, MalformedEntriesAreSafe) {
  const QByteArray odd =
      "{\"version\":1,\"topBuilder\":{\"instances\":["
      "{\"file\":\"su1_a.xlsx\",\"count\":999,\"names\":[\"x\"],"
      "\"autoNumber\":\"yes\"},{\"file\":\"\"},\"bad\","
      "{\"file\":\"su2_b.xlsx\",\"count\":0,\"shareClockReset\":3}]}}";
  toolbox::WorkspaceState out;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(odd, out, error))
      << error.toStdString();
  ASSERT_EQ(out.topInstances.size(), 2);
  EXPECT_EQ(out.topInstances.at(0).count, toolbox::kMaxTopInstances);
  EXPECT_FALSE(out.topInstances.at(0).autoNumber);
  EXPECT_EQ(out.topInstances.at(1).count, 1);
  EXPECT_TRUE(out.topInstances.at(1).shareClockReset);
  QString error2;
  toolbox::WorkspaceState out2;
  EXPECT_TRUE(toolbox::workspaceFromJson(
      "{\"version\":1,\"topBuilder\":{\"instances\":7}}", out2, error2));
  EXPECT_TRUE(out2.topInstances.isEmpty());
}

TEST(WorkspaceInstances, ControlCharsInNamesAreRejected) {
  const QByteArray bad =
      "{\"version\":1,\"topBuilder\":{\"instances\":["
      "{\"file\":\"su1_a.xlsx\",\"count\":2,\"names\":[\"a\\nbad\"]}]}}";
  toolbox::WorkspaceState out;
  QString error;
  EXPECT_FALSE(toolbox::workspaceFromJson(bad, out, error));
  EXPECT_TRUE(error.contains("제어문자"));
  const QByteArray bidi =
      "{\"version\":1,\"topBuilder\":{\"instances\":["
      "{\"file\":\"su1_a.xlsx\",\"count\":2,\"names\":[\"a\\u202Ebad\"]}]}}";
  QString error2;
  EXPECT_FALSE(toolbox::workspaceFromJson(bidi, out, error2));
}
