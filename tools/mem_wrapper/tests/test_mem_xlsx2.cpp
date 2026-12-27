#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include "api/MemBuilder.h"

#ifdef MEM_HAS_XLSX_TEST
TEST(MemXlsx, BrokenFileShowsReadableError) {
  QTemporaryDir dir;
  ASSERT_TRUE(dir.isValid());
  const QString path = dir.filePath("broken.xlsx");
  QFile f(path);
  ASSERT_TRUE(f.open(QIODevice::WriteOnly));
  f.write("not an excel file");
  f.close();
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromExcel(path, r));
  EXPECT_FALSE(r.errorText().isEmpty());
  EXPECT_FALSE(mem::buildFromExcel(dir.filePath("nope.xlsx"), r));
  EXPECT_TRUE(r.errorText().contains("[PC 환경 확인]"));
}
#endif
