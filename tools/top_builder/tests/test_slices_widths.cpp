#include <gtest/gtest.h>
#include "generator/TopGenerator.h"
#include "validator/NetValidator.h"
#include "inst_util.h"
#include "test_util.h"

using testutil::makeRow;

namespace {
const top::NetInfo* findNet(const QVector<top::NetInfo>& nets,
                            const QString& name) {
  for (const top::NetInfo& n : nets) {
    if (n.name == name) { return &n; }
  }
  return nullptr;
}
}  // namespace

TEST(SliceWidths, DeclarationSpanIsInferredAndGenerated) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "src_a", {
          makeRow(2, "input", "8", "a", "din[7:0]", "input"),
          makeRow(3, "output", "8", "y", "bus[15:8]", "wire")}, errors),
      testutil::makeModule(2, "src_b", {
          makeRow(2, "input", "8", "a", "din[15:8]", "input"),
          makeRow(3, "output", "8", "y", "bus[7:0]", "wire")}, errors),
      testutil::makeModule(3, "sink", {
          makeRow(2, "input", "8", "d", "bus[7:0]", "wire"),
          makeRow(3, "input", "8", "e", "bus[15:8]", "wire"),
          makeRow(4, "output", "8", "q", "dout[7:0]", "output")}, errors),
      testutil::makeModule(4, "sink2", {
          makeRow(2, "output", "8", "q", "dout[15:8]", "output")}, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty()) << errors.first().toText().toStdString();
  const top::NetInfo* bus = findNet(chk.nets, "bus");
  ASSERT_NE(bus, nullptr);
  EXPECT_TRUE(bus->sliced);
  EXPECT_EQ(bus->spanHi, 15);
  EXPECT_EQ(bus->bitDepth, QString("16"));
  EXPECT_EQ(findNet(chk.nets, "din")->bitDepth, QString("16"));
  EXPECT_EQ(findNet(chk.nets, "dout")->bitDepth, QString("16"));
  QString code, err;
  ASSERT_TRUE(top::generateTop("top", mods, chk.nets, chk.params, code, err))
      << err.toStdString();
  EXPECT_TRUE(testutil::hasCode(code, "  input  [15:0] din,"));
  EXPECT_TRUE(testutil::hasCode(code, "  output [15:0] dout"));
  EXPECT_TRUE(testutil::hasCode(code, "  wire [15:0] bus;"));
  EXPECT_TRUE(testutil::hasCode(code, "    .y (bus[15:8])"));
  EXPECT_TRUE(testutil::hasCode(code, "    .y (bus[7:0])"));
  EXPECT_TRUE(testutil::hasCode(code, "    .d (bus[7:0]),"));
  EXPECT_TRUE(testutil::hasCode(code, "    .e (bus[15:8]),"));
  EXPECT_TRUE(testutil::hasCode(code, "    .q (dout[7:0])"));
  EXPECT_TRUE(testutil::hasCode(code, "    .q (dout[15:8])"));
}

TEST(SliceWidths, MismatchReportsPortVersusSlice) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", {
          makeRow(2, "input", "8", "d", "bus[3:0]", "wire")}, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(instutil::hasExcelError(
      errors, "포트 폭 8비트 vs 슬라이스 bus[3:0] 4비트 불일치"));
  EXPECT_TRUE(errors.first().toText().contains("해결:"));
}

TEST(SliceWidths, SymbolicWidthCannotBeSliced) {
  QVector<top::SourceError> errors;
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", {
          makeRow(2, "input", "WIDTH", "d", "cfg[7:0]", "wire")}, errors)};
  top::validateNets(mods, errors);
  EXPECT_TRUE(instutil::hasExcelError(errors, "정수가 아니어서"));
  QVector<top::SourceError> errors2;
  const QVector<top::ModuleSource> mods2 = {
      testutil::makeModule(1, "m2", {
          makeRow(2, "input", "WIDTH", "d", "cfg", "wire"),
          makeRow(3, "input", "8", "e", "cfg[7:0]", "wire")}, errors2)};
  top::validateNets(mods2, errors2);
  EXPECT_TRUE(instutil::hasExcelError(errors2, "함께 쓸 수 없습니다"));
}
