#include <gtest/gtest.h>
#include <QString>
#include "builder/InstanceExpand.h"
#include "generator/TopGenerator.h"
#include "lint_dump_util.h"
#include "test_util.h"
#include "validator/NetValidator.h"

namespace {
QString generateBypassDump(const QString& topName,
                           const QVector<top::ModuleSource>& mods) {
  QVector<top::SourceError> errors;
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  if (!errors.isEmpty()) {
    ADD_FAILURE() << errors.first().toText().toStdString();
    return QString();
  }
  QString code, err;
  if (!top::generateTop(topName, mods, chk.nets, chk.params, code, err)) {
    ADD_FAILURE() << err.toStdString();
    return QString();
  }
  EXPECT_TRUE(lintdump::dumpTop(topName, topName, mods, chk.params, code));
  return code;
}
}  // namespace

TEST(LintDump, BypassToggleScenario) {
  QVector<top::SourceError> errors;
  const top::ModuleSource fifo = testutil::makeModule(1, "fifo", {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
      testutil::makeRow(3, "input", "8", "din", "data_in", "input"),
      testutil::makeRow(4, "output", "8", "dout", "data_out", "output")},
      errors);
  ASSERT_TRUE(errors.isEmpty());
  top::InstanceOptions opt;
  opt.bypass = true;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert(fifo.fileName, opt);
  const QVector<top::ModuleSource> mods =
      top::expandModuleInstances({fifo}, opts, errors);
  ASSERT_TRUE(errors.isEmpty());
  const QString code =
      generateBypassDump("top_bypass", mods);
  ASSERT_FALSE(code.isEmpty());
  EXPECT_TRUE(code.contains("  fifo_bypass su1_fifo (  // bypass\n"));
}
