#include <gtest/gtest.h>
#include <QString>
#include "builder/InstanceExpand.h"
#include "generator/TopGenerator.h"
#include "lint_dump_util.h"
#include "validator/NetValidator.h"
#include "test_util.h"

namespace {
QString dumpTopSlices(const QString& topName,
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

TEST(LintDump, MultiInstanceAndBitSlices) {
  QVector<top::SourceError> errors;
  const top::ModuleSource lane = testutil::makeModule(1, "lane", {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
      testutil::makeRow(3, "input", "1", "rst_n", "rst_n", "input"),
      testutil::makeRow(4, "input", "8", "din", "data_{i}", "input"),
      testutil::makeRow(5, "output", "8", "dout", "result_{i}", "output")},
      errors);
  const top::ModuleSource slicer = testutil::makeModule(2, "slicer", {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
      testutil::makeRow(3, "input", "8", "a", "in_bus[15:8]", "input"),
      testutil::makeRow(4, "input", "8", "b", "in_bus[7:0]", "input"),
      testutil::makeRow(5, "output", "8", "q", "out_bus[15:8]", "output"),
      testutil::makeRow(6, "output", "8", "r", "out_bus[7:0]", "output")},
      errors);
  const top::ModuleSource splitter = testutil::makeModule(3, "splitter", {
      testutil::makeRow(2, "input", "1", "clk", "clk", "input"),
      testutil::makeRow(3, "output", "8", "y", "mid[15:8]", "wire"),
      testutil::makeRow(4, "output", "8", "z", "mid[7:0]", "wire")}, errors);
  const top::ModuleSource joiner = testutil::makeModule(4, "joiner", {
      testutil::makeRow(2, "input", "8", "a", "mid[7:0]", "wire"),
      testutil::makeRow(3, "input", "8", "b", "mid[15:8]", "wire"),
      testutil::makeRow(4, "output", "1", "flag", "NC", "")}, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  top::InstanceOptions opt;
  opt.count = 3;
  opt.autoNumber = true;
  QMap<QString, top::InstanceOptions> opts;
  opts.insert(lane.fileName, opt);
  const QVector<top::ModuleSource> mods = top::expandModuleInstances(
      {lane, slicer, splitter, joiner}, opts, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const QString code = dumpTopSlices("top_inst_slice", mods);
  ASSERT_FALSE(code.isEmpty());
  EXPECT_TRUE(code.contains("lane su1_lane_0 ("));
  EXPECT_TRUE(code.contains("lane su1_lane_2 ("));
  EXPECT_TRUE(testutil::hasCode(code, "  wire [15:0] mid;"));
  EXPECT_TRUE(testutil::hasCode(code, "  input  [15:0] in_bus,"));
  EXPECT_TRUE(testutil::hasCode(code, "  output [15:0] out_bus"));
}
