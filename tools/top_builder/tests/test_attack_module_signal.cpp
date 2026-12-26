#include <gtest/gtest.h>
#include "validator/ModuleSignalChecks.h"
#include "test_util.h"

TEST(AttackNames, SameModulePortMismatchAndDuplicateSignal) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "8", "d", "din", "input"),
      testutil::makeRow(3, "output", "8", "q", "dout", "output")};
  QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "d", "din2", "input"),
      testutil::makeRow(3, "output", "8", "q", "dout2", "output"),
      testutil::makeRow(4, "input", "1", "en", "NC", "")};
  QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "fifo", r1, errors),
      testutil::makeModule(2, "fifo", r2, errors)};
  ASSERT_TRUE(errors.isEmpty());
  top::checkModuleSignals(mods, errors);
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "포트 목록이 다릅니다"));
  EXPECT_TRUE(testutil::hasErrorContaining(errors, "'en'"));

  QVector<top::SourceError> e2;
  QVector<top::InputRow> dup = {
      testutil::makeRow(2, "input", "8", "d", "n1", "input"),
      testutil::makeRow(3, "input", "8", "d", "n2", "input")};
  QVector<top::ModuleSource> m2 = {
      testutil::makeModule(1, "m", dup, e2)};
  ASSERT_TRUE(e2.isEmpty());
  top::checkModuleSignals(m2, e2);
  EXPECT_TRUE(testutil::hasErrorAtRow(e2, 3, "중복"));

  QVector<top::SourceError> e3;
  QVector<top::InputRow> ra = {
      testutil::makeRow(2, "input", "8", "d", "din", "input"),
      testutil::makeRow(3, "output", "8", "q", "dout", "output")};
  QVector<top::InputRow> rb = {
      testutil::makeRow(2, "output", "8", "q", "dout2", "output"),
      testutil::makeRow(3, "input", "8", "d", "din2", "input")};
  QVector<top::ModuleSource> mods3 = {
      testutil::makeModule(1, "fifo", ra, e3),
      testutil::makeModule(2, "fifo", rb, e3)};
  ASSERT_TRUE(e3.isEmpty());
  top::checkModuleSignals(mods3, e3);
  EXPECT_TRUE(e3.isEmpty());
}
