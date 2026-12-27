#include <gtest/gtest.h>
#include <QMap>
#include "builder/InstanceExpand.h"
#include "bypass_top_util.h"
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"

TEST(BypassTop, ToggleReplacesModuleNameAndKeepsStemInstance) {
  QVector<top::SourceError> errors;
  top::InstanceOptions opt;
  opt.bypass = true;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su1_fifo.xlsx", opt);
  const QVector<top::ModuleSource> mods = top::expandModuleInstances(
      {bypasstop::fifoDef()}, opts, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  ASSERT_EQ(mods.size(), 1);
  EXPECT_EQ(mods.at(0).instanceName, QString("su1_fifo"));
  EXPECT_TRUE(mods.at(0).bypass);
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty());
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err))
      << err.toStdString();
  EXPECT_TRUE(code.contains("  fifo_bypass su1_fifo (  // bypass\n"));
  EXPECT_FALSE(code.contains("  fifo su1_fifo ("));
  EXPECT_TRUE(code.contains("// Modules: fifo_bypass (su1_fifo)\n"));
  EXPECT_TRUE(code.contains(".dout (data_out)"));
}

TEST(BypassTop, ToggleOffIsFullyBackwardCompatible) {
  QVector<top::SourceError> errors;
  QVector<top::ModuleSource> defs = {bypasstop::fifoDef()};
  const QVector<top::ModuleSource> mods =
      top::expandModuleInstances(defs, {}, errors);
  ASSERT_TRUE(errors.isEmpty());
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err));
  EXPECT_TRUE(code.contains("  fifo su1_fifo (\n"));
  EXPECT_FALSE(code.contains("bypass"));
}

TEST(BypassTop, MultiInstanceBypassReplacesEachModuleType) {
  QVector<top::SourceError> errors;
  top::InstanceOptions opt;
  opt.count = 2;
  opt.autoNumber = true;
  opt.bypass = true;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert("su1_fifo.xlsx", opt);
  const QVector<top::ModuleSource> mods = top::expandModuleInstances(
      {bypasstop::fifoDef()}, opts, errors);
  ASSERT_TRUE(errors.isEmpty());
  EXPECT_EQ(mods.at(0).instanceName, QString("su1_fifo_0"));
  EXPECT_EQ(mods.at(1).instanceName, QString("su1_fifo_1"));
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err))
      << err.toStdString();
  EXPECT_TRUE(code.contains("  fifo_bypass su1_fifo_0 (  // bypass\n"));
  EXPECT_TRUE(code.contains("  fifo_bypass su1_fifo_1 (  // bypass\n"));
}
