#include <gtest/gtest.h>
#include <QFile>
#include <QString>
#include <QTemporaryDir>
#include "SimTools.h"
#include "verify/TopBuildCli.h"

namespace {

QString concatExcelDir() {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/concat_roundtrip";
}

QString readText(const QString& path) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(f.readAll());
}

}  // namespace

TEST(TopCliRun, EmitL2TbAndSimExitCodes) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString tb = tmp.filePath("l2tb.v");
  const auto emitTb = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--top", "concat_top",
       "--emit-l2-tb", tb});
  EXPECT_EQ(emitTb.exitCode, 0) << emitTb.output.toStdString();
  EXPECT_TRUE(readText(tb).contains("L2_SUMMARY"));
  const auto sim = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--top", "concat_top", "--sim"});
  const bool hasTools = toolbox::locateSimTools().ok;
  if (hasTools) {
    EXPECT_EQ(sim.exitCode, 0) << sim.output.toStdString();
  } else {
    EXPECT_EQ(sim.exitCode, 3) << sim.output.toStdString();
  }
  EXPECT_TRUE(sim.output.contains("L2 검증"));
#endif
}

TEST(TopCliRun, ExcelFileListAndUnresolvedSimSkip) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = concatExcelDir();
  const QString list = dir + "/su1_leaf.xlsx," + dir + "/su2_src.xlsx";
  const auto files = top::verify::executeTopBuildCli(
      {"--excel", list, "--top", "concat_top", "--verify"});
  EXPECT_EQ(files.exitCode, 0) << files.output.toStdString();
  const QString basicDir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic";
  const auto skip = top::verify::executeTopBuildCli(
      {"--excel", basicDir, "--top", "basic_top", "--sim"});
  EXPECT_EQ(skip.exitCode, 0) << skip.output.toStdString();
  EXPECT_TRUE(skip.output.contains("SKIP (unresolved width)"));
#endif
}
