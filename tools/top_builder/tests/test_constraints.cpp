#include <gtest/gtest.h>
#include "generator/ConstraintDraft.h"
#include "validator/NetValidator.h"
#include "test_util.h"

namespace {

top::NetCheckOutput sampleNets() {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "1", "clk", "clk_sys", "input"),
      testutil::makeRow(3, "input", "1", "rst_n", "rst_n", "input"),
      testutil::makeRow(4, "input", "8", "a", "data_in", "input"),
      testutil::makeRow(5, "output", "8", "y", "mid", "wire")};
  QVector<top::InputRow> r2 = {
      testutil::makeRow(2, "input", "8", "d", "mid", "wire"),
      testutil::makeRow(3, "output", "8", "q", "data_out", "output")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", r1, errors),
      testutil::makeModule(2, "m2", r2, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  EXPECT_TRUE(errors.isEmpty());
  return chk;
}

}  // namespace

TEST(ConstraintDraft, SdcTemplateCoversPortsByDirection) {
  const QString text = top::buildConstraintDraft("top", sampleNets().nets,
                                                 false);
  EXPECT_TRUE(text.contains("Top module: top"));
  EXPECT_TRUE(text.contains(
      "# create_clock -name <TODO: clock_name> -period <TODO: period_ns> "
      "[get_ports {clk_sys}]"));
  EXPECT_TRUE(text.contains(
      "# set_false_path -from [get_ports {rst_n}]"));
  EXPECT_TRUE(text.contains("[get_ports {data_in}]"));
  EXPECT_TRUE(text.contains("[get_ports {data_out}]"));
  EXPECT_TRUE(text.contains("set_input_delay"));
  EXPECT_TRUE(text.contains("set_output_delay"));
  EXPECT_FALSE(text.contains("PACKAGE_PIN"));
  EXPECT_FALSE(text.contains("get_ports {mid}"));
  EXPECT_TRUE(text.contains("<TODO:"));
}

TEST(ConstraintDraft, XdcAddsPackagePinPlaceholders) {
  const QString text = top::buildConstraintDraft("top", sampleNets().nets,
                                                 true);
  EXPECT_TRUE(text.contains(
      "# set_property PACKAGE_PIN <TODO: pin> [get_ports {clk_sys}]"));
  EXPECT_TRUE(text.contains(
      "# set_property IOSTANDARD <TODO: LVCMOS33> [get_ports {data_out}]"));
  EXPECT_TRUE(text.contains("set_property PACKAGE_PIN <TODO: pin> "
                            "[get_ports {data_in}]"));
}

TEST(ConstraintDraft, MissingClockIsNotedNotInvented) {
  QVector<top::SourceError> errors;
  QVector<top::InputRow> r1 = {
      testutil::makeRow(2, "input", "8", "a", "data_in", "input")};
  const QVector<top::ModuleSource> mods = {
      testutil::makeModule(1, "m1", r1, errors)};
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  const QString text = top::buildConstraintDraft("top", chk.nets, false);
  EXPECT_TRUE(text.contains("no clock-name input port found"));
  EXPECT_FALSE(text.contains("create_clock -name"));
}
