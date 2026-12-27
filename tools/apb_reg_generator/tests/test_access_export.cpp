#include <gtest/gtest.h>
#include "generator/CHeaderGenerator.h"
#include "generator/SpecDocGenerator.h"
#include "generator/VerilogGenerator.h"
#include "test_util.h"

TEST(AccessRules, CHeaderAndSpecShowAccessReset) {
  apb::MapDocument doc;
  doc.loaded = true;
  apb::AddressRow w1c = testutil::makeRow(0, "[7:0] stat", "15", "X");
  w1c.accessText = "w1c";
  w1c.resetText = "0x0F";
  apb::AddressRow rc = testutil::makeRow(1, "[7:0] evt", "0", "X");
  rc.accessText = "RC";
  rc.resetText = "8'hA5";
  apb::AddressRow rw = testutil::makeRow(2, "[7:0] ctrl", "0", "X");
  rw.accessText = "RW";
  rw.resetText = "90";
  doc.rows.append(w1c);
  doc.rows.append(rc);
  doc.rows.append(rw);
  const apb::ValidationResult res = testutil::validate(doc, "my_regs");
  ASSERT_TRUE(res.ok()) << res.errors.first().toText().toStdString();
  const QString h = apb::CHeaderGenerator::generate(res.design, "my_regs");
  EXPECT_TRUE(h.contains("MY_REGS_BYTE_000_W1C"));
  EXPECT_TRUE(h.contains("0x000000FFu"));
  EXPECT_TRUE(h.contains("BYTE_000_RC"));
  EXPECT_TRUE(h.contains("0x00000000u"));
  const QString html = apb::SpecDocGenerator::generateHtml(res.design, "x");
  EXPECT_TRUE(html.contains("<th>Access</th>"));
  EXPECT_TRUE(html.contains("<td>W1C</td>"));
  EXPECT_TRUE(html.contains("<td>RC</td>"));
  EXPECT_TRUE(html.contains("W1C = 1 쓰면 0으로 초기화"));
  const QString md = apb::SpecDocGenerator::generateMarkdown(res.design, "x");
  EXPECT_TRUE(md.contains("| W1C | 0x0F |"));
}
