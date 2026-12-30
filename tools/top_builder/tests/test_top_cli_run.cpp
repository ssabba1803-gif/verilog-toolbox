#include <gtest/gtest.h>
#include <QRegularExpression>
#include <QFile>
#include <QString>
#include <QTemporaryDir>
#include "verify/TopBuildCli.h"

namespace {

QString concatExcelDir() {
  return QString::fromUtf8(TOP_FIXTURE_DIR) + "/concat_roundtrip";
}

bool writeText(const QString& path, const QString& text) {
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) { return false; }
  const QByteArray d = text.toUtf8();
  return f.write(d) == d.size();
}

QString readText(const QString& path) {
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return QString(); }
  return QString::fromUtf8(f.readAll());
}

}  // namespace

TEST(TopCliRun, GenerateVerifyReportAndExternalVerify) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  QTemporaryDir tmp;
  const QString outTop = tmp.filePath("out.v");
  const QString rep = tmp.filePath("rep.txt");
  const QString csv = tmp.filePath("rep.csv");
  const auto gen = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--top", "concat_top",
       "--out", outTop, "--verify", "--report", rep});
  EXPECT_EQ(gen.exitCode, 0) << gen.output.toStdString();
  const QString code = readText(outTop);
  EXPECT_TRUE(code.contains("module concat_top"));
  EXPECT_TRUE(readText(rep).contains("판정: PASS"));
  const auto csvRun = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--top", "concat_top",
       "--verify", "--report", csv});
  EXPECT_EQ(csvRun.exitCode, 0);
  EXPECT_TRUE(readText(csv).startsWith("status,"));
  const auto ext = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--verify-external", outTop});
  EXPECT_EQ(ext.exitCode, 0) << ext.output.toStdString();
  EXPECT_TRUE(ext.output.contains("L1 검증 PASS"));
  const QString bad = tmp.filePath("bad.v");
  const QRegularExpression yRe(".y\\s*\\(y_out\\)");
  writeText(bad, QString(code).replace(yRe, ".y (bb)"));
  const auto extBad = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--verify-external", bad});
  EXPECT_EQ(extBad.exitCode, 1) << extBad.output.toStdString();
#endif
}

TEST(TopCliRun, MissingInputPathIsReportedClearly) {
  const QString missing =
      QString::fromUtf8(TOP_FIXTURE_DIR) + "/no_such_folder";
  const auto r = top::verify::executeTopBuildCli({"--excel", missing});
  EXPECT_EQ(r.exitCode, 2);
  EXPECT_TRUE(r.output.contains("찾을 수 없습니다"))
      << r.output.toStdString();
  EXPECT_TRUE(r.output.contains("[PC 환경 확인]"));
}

TEST(TopCliRun, StrictTreatsManualAsFail) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const auto normal = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--top", "concat_top", "--verify"});
  EXPECT_EQ(normal.exitCode, 0) << normal.output.toStdString();
  const auto strict = top::verify::executeTopBuildCli(
      {"--excel", concatExcelDir(), "--top", "concat_top",
       "--verify", "--strict"});
  EXPECT_EQ(strict.exitCode, 1) << strict.output.toStdString();
#endif
}
