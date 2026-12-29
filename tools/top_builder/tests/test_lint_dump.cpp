#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/TopGenerator.h"
#include "lint_dump_util.h"
#include "test_util.h"
#include "validator/NetValidator.h"

namespace {

QString generateDump(const QString& topName,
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

TEST(LintDump, SingleSubmoduleWithNcAndConst) {
  QVector<top::SourceError> errors;
  const QVector<top::InputRow> r = {
      testutil::makeRow(2, "input", "8", "a", "data_in", "input"),
      testutil::makeRow(3, "output", "8", "y", "data_out", "output"),
      testutil::makeRow(4, "output", "1", "flag", "NC", "nc"),
      testutil::makeRow(5, "input", "4", "mode", "4'hF", "const")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m_src", r, errors)};
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const QString code = generateDump("top_single", mods);
  ASSERT_FALSE(code.isEmpty());
  EXPECT_TRUE(code.contains("module top_single ("));
  EXPECT_TRUE(testutil::hasCode(code, ".flag (/*NC*/)"));
  EXPECT_TRUE(code.contains(".mode (4'hF)"));
}

TEST(LintDump, MultipleSubmodulesWithWireNet) {
  QVector<top::SourceError> errors;
  const QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "8", "a", "data_in", "input"),
      testutil::makeRow(3, "output", "8", "y", "mid", "wire")};
  const QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire"),
      testutil::makeRow(3, "output", "8", "q", "data_out", "output"),
      testutil::makeRow(4, "output", "1", "nc_o", "NC", "nc")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "leaf_a", r1, errors),
      testutil::makeModule(2, "leaf_b", r2, errors)};
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const QString code = generateDump("top_multi_wire", mods);
  ASSERT_FALSE(code.isEmpty());
  EXPECT_TRUE(code.contains("wire [7:0] mid;"));
  EXPECT_TRUE(code.contains("leaf_a su1_leaf_a ("));
  EXPECT_TRUE(code.contains("leaf_b su2_leaf_b ("));
}

TEST(LintDump, ParameterWidthExpressions) {
  QVector<top::SourceError> errors;
  const QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "WIDTH", "cfg", "cfg_bus", "input"),
      testutil::makeRow(3, "output", "8", "y", "data_out", "output"),
      testutil::makeRow(4, "input", "WIDTH+OFFSET", "wide", "wide_bus",
                        "input")};
  const QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "WIDTH", "cfg_i", "cfg_bus", "input"),
      testutil::makeRow(3, "output", "8", "q", "q_out", "output"),
      testutil::makeRow(4, "input", "WIDTH+OFFSET", "wide_i", "wide_bus",
                        "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "param_src", r1, errors),
      testutil::makeModule(2, "param_dst", r2, errors)};
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const QString code = generateDump("top_params", mods);
  ASSERT_FALSE(code.isEmpty());
  EXPECT_TRUE(testutil::hasCode(code, "[WIDTH-1:0] cfg_bus"));
  EXPECT_TRUE(testutil::hasCode(code, "[(WIDTH+OFFSET)-1:0] wide_bus"));
  EXPECT_TRUE(code.contains("// Parameters used: WIDTH, OFFSET"));
}
