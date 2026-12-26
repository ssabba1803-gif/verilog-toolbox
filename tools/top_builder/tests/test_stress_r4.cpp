#include <gtest/gtest.h>
#include "generator/TopGenerator.h"
#include "lint_dump_util.h"
#include "test_util.h"
#include "validator/NetValidator.h"

namespace {
QString pad2(int v) { return QString::number(v).rightJustified(2, '0'); }
top::InputRow mrow(int r, const char* dir, const char* w, const QString& sig,
                   const QString& net, const char* type) {
  return testutil::makeRow(r, dir, w, sig, net, type);
}
}  // namespace

TEST(StressR4, TwentyModulesHundredPortsGenerateAndLintDump) {
  QVector<top::ModuleSource> mods;
  QVector<top::SourceError> errors;
  for (int m = 0; m < 20; ++m) {
    QVector<top::InputRow> rows;
    int r = 2;
    for (int k = 0; k < 10; ++k) {
      rows << mrow(r++, "input", "8", QStringLiteral("in_") + pad2(k),
                   QStringLiteral("din_") + pad2(k), "input");
    }
    const int prev = (m + 19) % 20;
    for (int k = 0; k < 20; ++k) {
      rows << mrow(r++, "input", "16", QStringLiteral("sin_") + pad2(k),
                   QStringLiteral("w_") + pad2(prev) + "_" + pad2(k), "wire");
      rows << mrow(r++, "output", "16", QStringLiteral("sout_") + pad2(k),
                   QStringLiteral("w_") + pad2(m) + "_" + pad2(k), "wire");
    }
    for (int k = 0; k < 20; ++k) {
      rows << mrow(r++, "output", "8", QStringLiteral("doutp_") + pad2(k),
                   QStringLiteral("dout_") + pad2(m) + "_" + pad2(k),
                   "output");
    }
    for (int k = 0; k < 20; ++k) {
      rows << mrow(r++, "output", "1", QStringLiteral("nc_") + pad2(k),
                   "NC", "nc");
    }
    for (int k = 0; k < 10; ++k) {
      rows << mrow(r++, "input", "4", QStringLiteral("mode_") + pad2(k),
                   "4'h5", "const");
    }
    ASSERT_EQ(rows.size(), 100);
    mods << testutil::makeModule(m + 1, QStringLiteral("sub_") + pad2(m),
                                 rows, errors);
  }
  ASSERT_TRUE(errors.isEmpty())
      << (errors.isEmpty() ? "" : errors.first().toText().toStdString());
  const top::NetCheckOutput chk = top::validateNets(mods, errors);
  ASSERT_TRUE(errors.isEmpty())
      << (errors.isEmpty() ? "" : errors.first().toText().toStdString());
  QString code, err;
  ASSERT_TRUE(top::generateTop("stress20", mods, chk.nets, chk.params, code,
                               err)) << err.toStdString();
  EXPECT_EQ(code.count(" u_su"), 20);
  EXPECT_EQ(code.count("din_00"), 21);
  EXPECT_TRUE(code.contains("wire [15:0] w_00_00;"));
  EXPECT_TRUE(lintdump::dumpTop("stress20", "stress20", mods, chk.params,
                                code));
}
