#include <gtest/gtest.h>
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;
using testutil::makeModule;

TEST(SliceCover, SplitLoadsOnWireAreValid) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {
      makeModule(1, "src", {
          makeRow(2, "output", "8", "y", "bus[7:0]", "wire")}, errors),
      makeModule(2, "dst_lo", {
          makeRow(2, "input", "4", "d", "bus[3:0]", "wire")}, errors),
      makeModule(3, "dst_hi", {
          makeRow(2, "input", "4", "d", "bus[7:4]", "wire")}, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  ASSERT_EQ(chk.nets.size(), 1);
  EXPECT_EQ(chk.nets.first().bitDepth, QString("8"));
  EXPECT_EQ(chk.nets.first().spanHi, 7);
}

TEST(SliceCover, PartialWireAndMissingDriverBitsBlock) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> partial = {
      makeModule(1, "src", {
          makeRow(2, "output", "8", "y", "bus[7:0]", "wire")}, errors),
      makeModule(2, "dst", {
          makeRow(2, "input", "4", "d", "bus[3:0]", "wire")}, errors)};
  top::validateNets(partial, errors);
  EXPECT_TRUE(instutil::hasExcelError(errors, "한쪽만 연결된 부분 비트"));
  EXPECT_TRUE(instutil::hasExcelError(errors, "[7:4]"));
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> gap = {
      makeModule(1, "src", {
          makeRow(2, "output", "4", "y", "bus[7:4]", "wire")}, errors2),
      makeModule(2, "d1", {
          makeRow(2, "input", "4", "d", "bus[3:0]", "wire")}, errors2),
      makeModule(3, "d2", {
          makeRow(2, "input", "4", "d", "bus[7:4]", "wire")}, errors2)};
  top::validateNets(gap, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "드라이버"));
  EXPECT_TRUE(instutil::hasExcelError(errors2, "[3:0]"));
}

TEST(SliceCover, OverlappingDriversAreBlocked) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {
      makeModule(1, "a", {
          makeRow(2, "output", "8", "q", "bus[7:0]", "wire")}, errors),
      makeModule(2, "b", {
          makeRow(2, "output", "4", "q", "bus[7:4]", "wire")}, errors),
      makeModule(3, "c", {
          makeRow(2, "input", "8", "d", "bus[7:0]", "wire")}, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(instutil::hasExcelError(errors, "드라이버 충돌"));
  EXPECT_TRUE(instutil::hasExcelError(errors, "[7:4]"));
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> same = {
      makeModule(1, "a", {
          makeRow(2, "output", "4", "q", "bus[3:0]", "wire")}, errors2),
      makeModule(2, "b", {
          makeRow(2, "output", "4", "q", "bus[3:0]", "wire")}, errors2),
      makeModule(3, "c", {
          makeRow(2, "input", "4", "d", "bus[3:0]", "wire")}, errors2)};
  top::validateNets(same, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "드라이버 충돌"));
  EXPECT_TRUE(instutil::hasExcelError(errors2, "[3:0]"));
}
