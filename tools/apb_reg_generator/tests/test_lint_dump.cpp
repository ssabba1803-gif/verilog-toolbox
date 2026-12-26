#include <gtest/gtest.h>
#include <QString>
#include "generator/VerilogGenerator.h"
#include "lint_dump_util.h"
#include "test_util.h"

namespace {

QString generateDump(apb::MapDocument& doc, const QString& module) {
  const apb::ValidationResult result = testutil::validate(doc, module);
  if (!result.ok()) {
    ADD_FAILURE() << result.errors.first().toText().toStdString();
    return QString();
  }
  const QString code = apb::VerilogGenerator::generate(result.design, module);
  EXPECT_TRUE(lintdump::dumpModule(module, code));
  return code;
}

}  // namespace

TEST(LintDump, MixedRwRoInputAndPstrb) {
  apb::MapDocument doc = testutil::baseDoc();
  const QString code = generateDump(doc, "apb_base_mixed");
  EXPECT_TRUE(code.contains("module apb_base_mixed ("));
  EXPECT_TRUE(code.contains("if (PSTRB[1])"));
  EXPECT_TRUE(code.contains("wire [7:0] rd_002 = {cfgA[15]"));
}

TEST(LintDump, InputBigEndianTwoAddresses) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA[15:8]", "0", "O"));
  doc.rows.append(testutil::makeRow(1, "[7:0] cfgA[7:0]", "0", "O"));
  doc.conns.append(testutil::makeConn("cfgA", "15:0", "input"));
  const QString code = generateDump(doc, "apb_input_bigendian");
  EXPECT_TRUE(code.contains("wire [7:0] rd_000 = {cfgA[15]"));
  EXPECT_TRUE(code.contains(
      "9'h000: rdata_mux = {8'h00, 8'h00, rd_001, rd_000};"));
}

TEST(LintDump, ReverseRunOutputPort) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(
      0, "[4] rev[3], [5] rev[2], [6] rev[1], [7] rev[0], [3:0] lo"));
  doc.conns.append(testutil::makeConn("rev", "3:0", "output"));
  const QString code = generateDump(doc, "apb_reverse_run");
  EXPECT_TRUE(code.contains(
      "assign REG_rev[3:0] = {r_000[4], r_000[5], r_000[6], r_000[7]};"));
  EXPECT_TRUE(code.contains("assign rev = REG_rev;"));
}