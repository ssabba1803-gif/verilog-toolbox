#include <gtest/gtest.h>
#include <QMap>
#include "WorkspaceState.h"
#include "builder/InstanceExpand.h"
#include "bypass_top_util.h"
#include "generator/SubmoduleStub.h"
#include "generator/SvgGenerator.h"
#include "validator/NetValidator.h"

TEST(BypassTop, SvgAndStubShowBypassModule) {
  QVector<top::SourceError> errors;
  top::InstanceOptions opt;
  opt.bypass = true;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su1_fifo.xlsx", opt);
  const QVector<top::ModuleSource> mods = top::expandModuleInstances(
      {bypasstop::fifoDef()}, opts, errors);
  ASSERT_TRUE(errors.isEmpty());
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty());
  const QString svg = top::buildBlockSvg("top", mods, chk.nets);
  EXPECT_TRUE(svg.contains(">bypass</text>"));
  const QMap<QString, QString> stubs = top::buildSubmoduleStubs(mods, {});
  EXPECT_TRUE(stubs.contains("fifo_bypass_stub.v"));
  EXPECT_TRUE(stubs.value("fifo_bypass_stub.v").contains(
      "module fifo_bypass ("));
}

TEST(BypassTop, WorkspaceJsonRoundTripKeepsBypassFlag) {
  toolbox::WorkspaceState s;
  s.topName = "top";
  toolbox::TopInstanceEntry e;
  e.file = "su1_fifo.xlsx";
  e.count = 2;
  e.bypass = true;
  s.topInstances = {e};
  const QByteArray json = toolbox::workspaceToJson(s);
  EXPECT_TRUE(json.contains("\"bypass\": true"));
  toolbox::WorkspaceState back;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(json, back, error))
      << error.toStdString();
  ASSERT_EQ(back.topInstances.size(), 1);
  EXPECT_TRUE(back.topInstances.at(0).bypass);
  const QByteArray old =
      "{\"version\":1,\"topBuilder\":{\"instances\":[{\"file\":\"su1_a.xlsx\","
      "\"count\":2}]}}";
  toolbox::WorkspaceState oldOut;
  ASSERT_TRUE(toolbox::workspaceFromJson(old, oldOut, error))
      << error.toStdString();
  ASSERT_EQ(oldOut.topInstances.size(), 1);
  EXPECT_FALSE(oldOut.topInstances.at(0).bypass);
  const QVariantList vars = toolbox::topInstancesToVariant(back.topInstances);
  const QVector<toolbox::TopInstanceEntry> again =
      toolbox::topInstancesFromVariant(vars);
  ASSERT_EQ(again.size(), 1);
  EXPECT_TRUE(again.at(0).bypass);
}
