#include <gtest/gtest.h>
#include <stdlib.h>
#include <QDir>
#include <QString>
#include <QTemporaryDir>
#include "builder/TopBuilder.h"
#include "verify_fixture.h"
namespace {
using top::verify::Status;
using top::verify::VerifyResult;

// Windows에서는 _wputenv_s로 유니코드 환경 변수를 써야 한글 경로가 그대로
// 전달된다(_putenv_s는 ANSI 코드페이지로 해석해 깨진다).
void setEnvPath(const char* name, const QString& value) {
#ifdef Q_OS_WIN
  _wputenv_s(QString::fromLatin1(name).toStdWString().c_str(),
             value.toStdWString().c_str());
#else
  qputenv(name, value.toUtf8());
#endif
}

void restoreEnvPath(const char* name, const QString& old) {
#ifdef Q_OS_WIN
  _wputenv_s(QString::fromLatin1(name).toStdWString().c_str(),
             old.toStdWString().c_str());
#else
  if (old.isNull()) {
    qunsetenv(name);
    return;
  }
  qputenv(name, old.toUtf8());
#endif
}
}  // namespace
TEST(VerifyL1, BaseFixturePassesWithManualAndSkip) {
  const top::BuildResult b = vtest::baseFixture();
  ASSERT_TRUE(b.errors.isEmpty())
      << (b.errors.isEmpty() ? std::string()
                             : b.errors.first().toText().toStdString());
  const VerifyResult v = top::verify::verifyBuild("top_v", b);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v);
  EXPECT_TRUE(v.fatalError.isEmpty());
  EXPECT_EQ(v.failCount, 0);
  EXPECT_EQ(v.manualCount, 1);
  EXPECT_EQ(v.skipCount, 1);
  EXPECT_EQ(v.passBits, 38);
  EXPECT_EQ(v.checkedBits, 38);
  EXPECT_EQ(v.instanceCount, 2);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "d"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "hi"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "lo"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "q"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "mode"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "flag"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Manual, "note_in"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Skip, "pw"));
}
TEST(VerifyL1, PassesWithKoreanTempRoot) {
  // 한글 %TEMP%에서도 L1 slang 검증이 끝까지 돼야 한다(파일 대신 메모리 버퍼).
  QTemporaryDir tmp;
  ASSERT_TRUE(tmp.isValid());
  const QString kdir = tmp.filePath(QString::fromUtf8("한글_임시"));
  ASSERT_TRUE(QDir().mkpath(kdir));
  const QString oldTmpDir = qEnvironmentVariable("TMPDIR");
  const QString oldTmp = qEnvironmentVariable("TMP");
  const QString oldTemp = qEnvironmentVariable("TEMP");
  setEnvPath("TMPDIR", kdir);
  setEnvPath("TMP", kdir);
  setEnvPath("TEMP", kdir);
#ifndef Q_OS_WIN
  ASSERT_EQ(QDir::cleanPath(QDir::tempPath()), QDir::cleanPath(kdir));
#endif
  const top::BuildResult b = vtest::baseFixture();
  const VerifyResult v = top::verify::verifyBuild("top_v", b);
  restoreEnvPath("TMPDIR", oldTmpDir);
  restoreEnvPath("TMP", oldTmp);
  restoreEnvPath("TEMP", oldTemp);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v);
  EXPECT_TRUE(v.fatalError.isEmpty());
  EXPECT_EQ(v.failCount, 0);
  // 임시 파일을 만들지 않으므로 한글 임시 폴더에 찌꺼기가 남지 않는다.
  const QDir kd(kdir);
  EXPECT_TRUE(kd.entryList(QDir::AllEntries | QDir::NoDotAndDotDot)
                  .isEmpty());
}
TEST(VerifyL1, ConcatRoundTripPasses) {
  const top::BuildResult b = vtest::concatFixture();
  ASSERT_TRUE(b.errors.isEmpty())
      << (b.errors.isEmpty() ? std::string()
                             : b.errors.first().toText().toStdString());
  const VerifyResult v = top::verify::verifyBuild("top_v", b);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v) << b.code.toStdString();
  EXPECT_EQ(v.failCount, 0);
  EXPECT_EQ(v.passBits, 68);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "aa"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "zz"));
  EXPECT_EQ(vtest::count(v, Status::Bit), 0);
}
TEST(VerifyL1, ReportTextAndCsvContainSummary) {
  const top::BuildResult b = vtest::baseFixture();
  const VerifyResult v = top::verify::verifyBuild("top_v", b);
  const QString text = top::verify::verifyReportText(v);
  EXPECT_TRUE(text.contains("Top Builder L1 정적 왕복 검증 보고서"));
  EXPECT_TRUE(text.contains("Top: top_v"));
  EXPECT_TRUE(text.contains("판정: PASS"));
  EXPECT_TRUE(text.contains("[MANUAL]"));
  EXPECT_TRUE(text.contains("[SKIP]"));
  const QString csv = top::verify::verifyReportCsv(v);
  EXPECT_TRUE(csv.startsWith(
      "status,instance,module,port,dir,port_bits,expected,actual,"));
  EXPECT_TRUE(csv.contains("\"MANUAL\",\"su1_leaf\""));
  EXPECT_TRUE(csv.endsWith("\n"));
}
TEST(VerifyL1, WorkbookFixtureConcatRoundTripPasses) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) +
      "/concat_roundtrip";
  const top::BuildResult b = top::buildFromFolder(dir, "concat_top");
  ASSERT_TRUE(b.ok) << b.errors.first().toText().toStdString();
  const VerifyResult v = top::verify::verifyBuild("concat_top", b);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v);
  EXPECT_EQ(v.failCount, 0);
  EXPECT_EQ(v.manualCount, 1);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "aa"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "y"));
#endif
}
TEST(VerifyL1, WorkbookFixtureBasicPasses) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/basic";
  const top::BuildResult b = top::buildFromFolder(dir, "basic_top");
  ASSERT_TRUE(b.ok) << b.errors.first().toText().toStdString();
  const VerifyResult v = top::verify::verifyBuild("basic_top", b);
  EXPECT_TRUE(v.ok) << vtest::dumpRows(v);
  EXPECT_EQ(v.failCount, 0);
  EXPECT_EQ(v.skipCount, 2);
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "a"));
  EXPECT_TRUE(vtest::hasPortStatus(v, Status::Pass, "q"));
#endif
}
