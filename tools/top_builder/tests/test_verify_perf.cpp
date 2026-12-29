#include <gtest/gtest.h>
#include <QString>
#include <QVector>
#include <iostream>
#include "verify_fixture.h"

TEST(VerifyPerf, Large200InstancesUnder10s) {
  QVector<top::SourceError> errors;
  QVector<top::ModuleSource> mods;
  for (int i = 0; i < 200; ++i) {
    const QString tag = QString::number(i);
    QVector<top::InputRow> rows = {
        vtest::row(2, "input", "50", "a", ("in_" + tag).toUtf8().constData(),
                   "input"),
        vtest::row(3, "output", "50", "y", ("out_" + tag).toUtf8().constData(),
                   "output")};
    top::ModuleSource m = testutil::makeModule(
        i + 1, ("blk" + tag).toUtf8().constData(), rows, errors);
    m.instanceName = "u" + tag;
    mods.append(m);
  }
  const top::BuildResult b = vtest::makeBuild("big_top", mods, errors);
  ASSERT_TRUE(b.errors.isEmpty())
      << (b.errors.isEmpty() ? std::string()
                             : b.errors.first().toText().toStdString());
  const top::verify::VerifyResult v = top::verify::verifyBuild("big_top", b);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v);
  EXPECT_EQ(v.instanceCount, 200);
  EXPECT_EQ(v.checkedBits, 20000);
  EXPECT_EQ(v.passBits, 20000);
  EXPECT_EQ(v.failCount, 0);
  EXPECT_LT(v.elapsedMs, 10000);
  RecordProperty("elapsed_ms", std::to_string(v.elapsedMs));
  std::cout << "[BENCH] L1 200 instances / 20000 bits: "
            << v.elapsedMs << " ms" << std::endl;
}
