#include <gtest/gtest.h>
#include <QXmlStreamReader>
#include "builder/InstanceExpand.h"
#include "generator/ConstraintDraft.h"
#include "generator/SubmoduleStub.h"
#include "generator/SvgGenerator.h"
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;

namespace {
bool xmlOk(const QString& text) {
  QXmlStreamReader reader(text);
  while (!reader.atEnd()) { reader.readNext(); }
  return !reader.hasError();
}
}  // namespace

TEST(MultiSlice, ExpandedSlicesFeedGeneratorSvgStubConstraints) {
  QVector<top::SourceError> errors;
  const top::ModuleSource def = testutil::makeModule(1, "lane", {
      makeRow(2, "input", "1", "clk", "clk", "input"),
      makeRow(3, "input", "8", "din", "data_{i}[7:0]", "input"),
      makeRow(4, "output", "8", "dout", "out_{i}[7:0]", "output")}, errors);
  ASSERT_TRUE(errors.isEmpty());
  top::InstanceOptions opt;
  opt.count = 2;
  opt.autoNumber = true;
  QVector<top::SourceError> instErr;
  const QVector<top::ModuleSource> insts =
      instutil::expandOne(def, opt, instErr);
  ASSERT_TRUE(instErr.isEmpty()) << instErr.first().toText().toStdString();
  EXPECT_EQ(insts.at(1).rows.at(1).topNet, QString("data_1[7:0]"));
  const top::NetCheckOutput chk = top::validateNets(insts, instErr);
  ASSERT_TRUE(instErr.isEmpty())
      << instErr.first().toText().toStdString();
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", insts, chk.nets, chk.params, code, err))
      << err.toStdString();
  EXPECT_TRUE(testutil::hasCode(code, "  input  [7:0] data_0,"));
  EXPECT_TRUE(testutil::hasCode(code, "    .din (data_1[7:0]),"));
  EXPECT_TRUE(testutil::hasCode(code, "    .dout (out_1[7:0])"));
  const QString svg = top::buildBlockSvg("top", insts, chk.nets);
  EXPECT_TRUE(xmlOk(svg));
  EXPECT_TRUE(svg.contains("su1_lane_0"));
  EXPECT_TRUE(svg.contains("su1_lane_1"));
  const QMap<QString, QString> stubs =
      top::buildSubmoduleStubs(insts, chk.params);
  EXPECT_EQ(stubs.size(), 1);
  EXPECT_TRUE(stubs.value("lane_stub.v").contains("module lane ("));
  const QString sdc = top::buildConstraintDraft("top", chk.nets, true);
  EXPECT_TRUE(sdc.contains("[get_ports {data_0}]"));
  EXPECT_TRUE(sdc.contains("[get_ports {out_1}]"));
}

TEST(MultiSlice, SlicedWireSvgDrawsBothInstances) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "splitter", {
          makeRow(2, "output", "8", "y", "mid[15:8]", "wire"),
          makeRow(3, "output", "8", "z", "mid[7:0]", "wire")}, errors),
      testutil::makeModule(2, "joiner", {
          makeRow(2, "input", "8", "a", "mid[7:0]", "wire"),
          makeRow(3, "input", "8", "b", "mid[15:8]", "wire")}, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const QString svg = top::buildBlockSvg("top", mods, chk.nets);
  EXPECT_TRUE(xmlOk(svg));
  EXPECT_TRUE(svg.contains("splitter · su1_splitter"));
  EXPECT_TRUE(svg.contains("joiner · su2_joiner"));
  EXPECT_TRUE(svg.contains("ports 0 · wires 1 · modules 2"));
}
