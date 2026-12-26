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

TEST(LintDump, InternalOnlyAndExplicitOutput) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] hidden"));
  doc.rows.append(testutil::makeRow(1, "[7:0] shown"));
  doc.conns.append(testutil::makeConn("shown", "7:0", "output"));
  const QString code = generateDump(doc, "apb_internal_only");
  EXPECT_TRUE(code.contains("REG_hidden;  // internal (no port)"));
  EXPECT_TRUE(code.contains("assign shown = REG_shown;"));
}

TEST(LintDump, AllReadOnlyInputHasNoWriteBranch) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(0, "[7:0] cfgA", "0", "O"));
  doc.conns.append(testutil::makeConn("cfgA", "7:0", "input"));
  const QString code = generateDump(doc, "apb_read_only_all");
  EXPECT_TRUE(code.contains("input  wire [7:0]  cfgA"));
  EXPECT_FALSE(code.contains("else if (PSEL && PENABLE && PWRITE)"));
}

TEST(LintDump, Address511BoundaryWord) {
  apb::MapDocument doc;
  doc.loaded = true;
  doc.rows.append(testutil::makeRow(508, "[7:0] lo0"));
  doc.rows.append(testutil::makeRow(511, "[7:0] hi", "171"));
  const QString code = generateDump(doc, "apb_addr511");
  EXPECT_TRUE(code.contains("reg [7:0] r_511;"));
  EXPECT_TRUE(code.contains("9'h1FC: rdata_mux = {rd_511,"));
  EXPECT_TRUE(code.contains("if (PSTRB[3]) r_511 <= PWDATA[31:24];"));
}