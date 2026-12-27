#include <gtest/gtest.h>
#include <QFileInfo>
#include <QTemporaryDir>
#include "api/BypassBuilder.h"

namespace {

QString fixture(const char* name) {
  return QString::fromUtf8(BP_FIXTURE_DIR) + "/" + name;
}

bool hasError(const bypass::BypassResult& r, const QString& needle) {
  for (const bypass::SourceError& e : r.errors) {
    if (e.cause.contains(needle)) { return true; }
  }
  return false;
}

}  // namespace

TEST(BypassXlsx, BadSpecsAreBlockedWithExcelBadge) {
  bypass::BypassResult res;
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_width.xlsx"), res));
  EXPECT_TRUE(hasError(res, "폭 불일치"));
  EXPECT_TRUE(res.errorText().contains("[Excel 파일 수정]"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_missing.xlsx"), res));
  EXPECT_TRUE(hasError(res, "찾을 수 없습니다"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_outref.xlsx"), res));
  EXPECT_TRUE(hasError(res, "output 포트"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_const.xlsx"), res));
  EXPECT_TRUE(hasError(res, "형식이 올바르지 않습니다"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_overflow.xlsx"), res));
  EXPECT_TRUE(hasError(res, "폭 4비트를 넘습니다"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_constsize.xlsx"), res));
  EXPECT_TRUE(hasError(res, "폭 4비트를 넘습니다"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_inputspec.xlsx"), res));
  EXPECT_TRUE(hasError(res, "input 포트"));
  EXPECT_FALSE(bypass::buildFromExcel(fixture("bad_inout.xlsx"), res));
  EXPECT_TRUE(hasError(res, "inout"));
  EXPECT_TRUE(res.errors.first().toText().contains("원인:"));
  EXPECT_TRUE(res.errors.first().toText().contains("해결:"));
}

TEST(BypassXlsx, TemplateRoundTripKeepsPortsAndSpecs) {
  bypass::BypassResult res;
  ASSERT_TRUE(bypass::buildFromExcel(fixture("fifo6_bypass.xlsx"), res));
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath("fifo6_bypass_template.xlsx");
  QString err;
  ASSERT_TRUE(bypass::writeTemplate(path, &res.design, err))
      << err.toStdString();
  EXPECT_TRUE(QFileInfo::exists(path));
  bypass::BypassResult again;
  ASSERT_TRUE(bypass::buildFromExcel(path, again))
      << again.errorText().toStdString();
  EXPECT_EQ(again.moduleName, QString("fifo6"));
  EXPECT_EQ(again.rules.size(), res.rules.size());
  EXPECT_EQ(again.code, res.code);
}

TEST(BypassXlsx, BlankTemplateHasSixHeadersOnly) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath("bypass_template.xlsx");
  QString err;
  ASSERT_TRUE(bypass::writeTemplate(path, nullptr, err))
      << err.toStdString();
  bypass::BypassResult res;
  EXPECT_FALSE(bypass::buildFromExcel(path, res));
  EXPECT_TRUE(hasError(res, "포트가 한 개도 없습니다"));
}

TEST(BypassXlsx, MissingFileIsEnvironmentError) {
  bypass::BypassResult res;
  EXPECT_FALSE(bypass::buildFromExcel(fixture("no_such.xlsx"), res));
  EXPECT_TRUE(res.errorText().contains("[PC 환경 확인]"));
}
