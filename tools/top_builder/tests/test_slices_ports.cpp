#include <gtest/gtest.h>
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;
using testutil::makeModule;

TEST(SlicePorts, OutputPortSlicesFromTwoDrivers) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> ok = {
      makeModule(1, "a", {
          makeRow(2, "output", "8", "q", "dout[7:0]", "output")}, errors),
      makeModule(2, "b", {
          makeRow(2, "output", "8", "q", "dout[15:8]", "output")}, errors)};
  const top::NetCheckOutput chk = top::validateNets(ok, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  EXPECT_EQ(chk.nets.first().bitDepth, QString("16"));
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> gap = {
      makeModule(1, "a", {
          makeRow(2, "output", "8", "q", "dout[15:8]", "output")}, errors2)};
  top::validateNets(gap, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "드라이버"));
  EXPECT_TRUE(instutil::hasExcelError(errors2, "[7:0]"));
}

TEST(SlicePorts, InputPortLoadsMustCoverDeclaredBits) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> ok = {
      makeModule(1, "a", {
          makeRow(2, "input", "8", "d", "din[15:8]", "input")}, errors),
      makeModule(2, "b", {
          makeRow(2, "input", "8", "d", "din[7:0]", "input")}, errors)};
  const top::NetCheckOutput chk = top::validateNets(ok, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  EXPECT_EQ(chk.nets.first().bitDepth, QString("16"));
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> gap = {
      makeModule(1, "a", {
          makeRow(2, "input", "8", "d", "din[15:8]", "input")}, errors2),
      makeModule(2, "b", {
          makeRow(2, "input", "2", "d", "din[1:0]", "input")}, errors2)};
  top::validateNets(gap, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "한쪽만 연결된 부분 비트"));
  EXPECT_TRUE(instutil::hasExcelError(errors2, "[7:2]"));
}

TEST(SlicePorts, OverlappingLoadsAndDrivenInputErrors) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> fanout = {
      makeModule(1, "a", {
          makeRow(2, "input", "8", "d", "din[7:0]", "input")}, errors),
      makeModule(2, "b", {
          makeRow(2, "input", "8", "d", "din[7:0]", "input")}, errors)};
  EXPECT_TRUE(errors.isEmpty());
  (void)fanout;
  top::validateNets(fanout, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> driven = {
      makeModule(1, "a", {
          makeRow(2, "input", "8", "d", "din[7:0]", "input")}, errors2),
      makeModule(2, "b", {
          makeRow(2, "output", "8", "q", "din[7:0]", "input")}, errors2)};
  top::validateNets(driven, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "output이 물려"));
}

TEST(SlicePorts, PlainAndSlicedUsesOnSameNet) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> ok = {
      makeModule(1, "src", {
          makeRow(2, "output", "8", "y", "bus", "wire")}, errors),
      makeModule(2, "dst", {
          makeRow(2, "input", "8", "d", "bus[7:0]", "wire")}, errors)};
  const top::NetCheckOutput chk = top::validateNets(ok, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  EXPECT_EQ(chk.nets.first().bitDepth, QString("8"));
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> gap = {
      makeModule(1, "src", {
          makeRow(2, "output", "16", "y", "bus", "wire")}, errors2),
      makeModule(2, "dst", {
          makeRow(2, "input", "8", "d", "bus[15:8]", "wire")}, errors2)};
  top::validateNets(gap, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "한쪽만 연결된 부분 비트"));
}
