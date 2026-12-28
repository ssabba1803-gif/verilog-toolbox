#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include "generator/TopGenerator.h"
#include "lint_dump_util.h"
#include "test_util.h"
#include "validator/NetValidator.h"

TEST(LintDump, ConcatGeneration) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "16", "aa", "{bb,cc,dd}", "concat"),
      testutil::makeRow(3, "output", "8", "y", "y_out", "output")};
  top::ModuleSource sub = testutil::makeModule(1, "m_sub", r1, errors);
  sub.concatRows = {
      {2, "aa", "[15:8]", "bb", "[7:0]", "선언", "wire"},
      {3, "aa", "[7:4]", "cc", "[3:0]", "선언", "wire"},
      {4, "aa", "[3:0]", "dd", "[3:0]", "선언", "wire"}};
  QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "i_bb", "bb", "input"),
      testutil::makeRow(3, "input", "4", "i_cc", "cc", "input"),
      testutil::makeRow(4, "input", "4", "i_dd", "dd", "input")};
  const QVector<top::ModuleSource> mods = {
      sub, testutil::makeModule(2, "m_drv", r2, errors)};
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  QString code, err;
  ASSERT_TRUE(top::generateTop("top_concat", mods, chk.nets, chk.params,
                               code, err)) << err.toStdString();
  EXPECT_TRUE(code.contains("assign su1_m_sub_aa_cat[15:8] = bb[7:0];"))
      << code.toStdString();
  EXPECT_TRUE(lintdump::dumpTop("top_concat", "top_concat", mods,
                                chk.params, code));
}
