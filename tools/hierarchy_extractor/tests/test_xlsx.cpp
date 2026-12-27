#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "TestHarness.h"
#include "exporter/HierXlsxWriter.h"
#include "report/ReportBook.h"

HV_TEST(ReportBookXlsx) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("basic_hier"));
  const hv::ReportBook book = hv::buildReportBook(r);
  ctx.check(book.sheets.size() == 4, "4 sheets in book");
  ctx.check(book.sheets[0].rows.size() == 9, "9 hierarchy rows");
#ifdef HIER_HAS_XLSXWRITER
  QTemporaryDir dir;
  const QString path = dir.filePath("hier_test.xlsx");
  QString err;
  const bool ok = hv::writeReportXlsx(path, book, err);
  ctx.check(ok && err.isEmpty(), "xlsx written: " + err.toStdString());
  QFile f(path);
  const bool opened = f.open(QIODevice::ReadOnly);
  const QByteArray head = opened ? f.read(2) : QByteArray();
  ctx.check(QFileInfo(path).size() > 2000, "xlsx size > 2000 bytes");
  ctx.check(head == "PK", "xlsx starts with PK zip magic");
  QString err2;
  const bool bad = hv::writeReportXlsx(QString(), book, err2);
  ctx.check(!bad && !err2.isEmpty(), "empty path reports error");
#endif
}
