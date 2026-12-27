#include <gtest/gtest.h>
#include "builder/InstanceExpand.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;

TEST(InstanceRules, InvalidCustomNameIsSettingsError) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "8", "din", "din", "input")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  opt.names = {"1bad", "good"};
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, errors);
  EXPECT_TRUE(instutil::hasSettingsError(errors, "올바른 Verilog 식별자"));
  ASSERT_GE(insts.size(), 2);
  EXPECT_EQ(insts.at(0).instanceName, QString("u_su1_fifo_0"));
  EXPECT_EQ(insts.at(1).instanceName, QString("good"));
}

TEST(InstanceRules, DuplicateInstanceNamesAreSettingsErrors) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "8", "din", "din", "input")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  opt.names = {"same", "same"};
  QVector<top::SourceError> errors;
  instutil::expandOne(def, opt, errors);
  EXPECT_TRUE(instutil::hasSettingsError(errors, "중복"));
  QVector<top::SourceError> errors2;
  QMap<QString, top::InstanceOptions> opts;
  const top::ModuleSource b = testutil::makeModule(2, "fifo", {
      makeRow(2, "input", "8", "din", "din", "input")}, err);
  opt.count = 1;
  opt.names = {"clash"};
  opts.insert(def.fileName, opt);
  opts.insert(b.fileName, opt);
  top::expandModuleInstances({def, b}, opts, errors2);
  EXPECT_TRUE(instutil::hasSettingsError(errors2, "중복"));
}

TEST(InstanceRules, InstanceCountOutOfRangeIsSettingsError) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "8", "din", "din", "input")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 0;
  QVector<top::SourceError> errors;
  instutil::expandOne(def, opt, errors);
  EXPECT_TRUE(instutil::hasSettingsError(errors, "허용 범위"));
  top::InstanceOptions big;
  big.count = top::kMaxInstancesPerModule + 1;
  QVector<top::SourceError> errors2;
  instutil::expandOne(def, big, errors2);
  EXPECT_TRUE(instutil::hasSettingsError(errors2, "허용 범위"));
}
