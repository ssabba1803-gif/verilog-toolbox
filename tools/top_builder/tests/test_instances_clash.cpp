#include <gtest/gtest.h>
#include "builder/InstanceExpand.h"
#include "builder/TopBuilder.h"
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;

TEST(InstanceRules, InstanceNameClashesWithNetAreSettings) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "8", "din", "u_su1_fifo_0", "input")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, errors);
  ASSERT_TRUE(errors.isEmpty());
  top::validateNets(insts, errors);
  EXPECT_TRUE(instutil::hasSettingsError(errors, "인스턴스 이름"));
}

TEST(InstanceRules, InstanceNameClashesWithTopName) {
  QVector<top::SourceError> err;
  const top::ModuleSource def = testutil::makeModule(1, "fifo", {
      makeRow(2, "input", "1", "clk", "clk", "input"),
      makeRow(3, "input", "8", "din", "data_in", "input"),
      makeRow(4, "output", "8", "dout", "data_out", "output")}, err);
  ASSERT_TRUE(err.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  opt.autoNumber = true;
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, errors);
  ASSERT_TRUE(errors.isEmpty());
  const top::NetCheckOutput chk = top::validateNets(insts, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  top::BuildResult parsed;
  parsed.modules = insts;
  parsed.nets = chk.nets;
  parsed.params = chk.params;
  QString code, errText;
  EXPECT_FALSE(top::regenerateTop(parsed, "u_su1_fifo_0", code, errText));
  EXPECT_TRUE(errText.contains("인스턴스 이름"));
  EXPECT_FALSE(top::regenerateTop(parsed, "u_su1_fifo_1", code, errText));
  EXPECT_TRUE(top::regenerateTop(parsed, "soc_top", code, errText));
}
