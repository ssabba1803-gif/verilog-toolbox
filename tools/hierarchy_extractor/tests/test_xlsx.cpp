#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include "TestHarness.h"
#include "exporter/HierXlsxWriter.h"
#include "report/ReportBook.h"
#ifdef HIER_HAS_OPENXLSX_TEST
#include <OpenXLSX.hpp>
#endif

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

HV_TEST(XlsxNonAsciiPath) {
#ifdef HIER_HAS_XLSXWRITER
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("basic_hier"));
  const hv::ReportBook book = hv::buildReportBook(r);
  QTemporaryDir dir;
  const QString sub = dir.filePath(QString::fromUtf8("한글_출력"));
  ctx.check(QDir().mkpath(sub), "korean output dir created");
  const QString path = sub + QString::fromUtf8("/계층_보고서.xlsx");
  QString err;
  const bool ok = hv::writeReportXlsx(path, book, err);
  ctx.check(ok && err.isEmpty(), "xlsx written: " + err.toStdString());
  QFile f(path);
  ctx.check(f.open(QIODevice::ReadOnly) && f.read(2) == "PK",
            "xlsx starts with PK zip magic");
#else
  ctx.check(true, "xlsxwriter 미연결: 생략");
#endif
}

HV_TEST(SavedXlsxKeepsDiagnostics) {
#ifdef HIER_HAS_OPENXLSX_TEST
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("syntax_err"));
  ctx.check(!r.diagnostics.empty(), "syntax_err has diagnostics");
  const hv::ReportBook book = hv::buildReportBook(r);
  QTemporaryDir dir;
  const QString path = dir.filePath("hier_diag.xlsx");
  QString err;
  ctx.check(hv::writeReportXlsx(path, book, err),
            "xlsx written: " + err.toStdString());
  OpenXLSX::XLDocument doc;
  doc.open(path.toUtf8().toStdString());
  auto ws = doc.workbook().worksheet(
      QStringLiteral("요약·점검").toUtf8().toStdString());
  bool hasError = false;
  bool hasBroken = false;
  for (uint32_t row = 1; row <= ws.rowCount(); ++row) {
    for (uint16_t col = 1; col <= 3; ++col) {
      auto cell = ws.cell(OpenXLSX::XLCellReference(row, col));
      if (cell.value().type() != OpenXLSX::XLValueType::String) { continue; }
      const std::string text = cell.value().get<std::string>();
      if (text.find("[ERROR]") != std::string::npos) { hasError = true; }
      if (text.find("broken.sv") != std::string::npos) { hasBroken = true; }
    }
  }
  doc.close();
  ctx.check(hasError && hasBroken,
            "saved xlsx 요약·점검 sheet contains diagnostics");
#else
  ctx.check(true, "OpenXLSX 미연결: xlsx 진단 검증 생략");
#endif
}

HV_TEST(SyntaxTxtKeepsDiagnostics) {
  const hv::SyntaxReport rep =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("syntax_err"));
  ctx.check(rep.text.find("[ERROR]") != std::string::npos,
            "syntax txt keeps [ERROR]");
  ctx.check(rep.text.find("broken.sv:6") != std::string::npos,
            "syntax txt keeps broken.sv:6");
  ctx.check(rep.text.find("원인:") != std::string::npos,
            "syntax txt keeps cause detail");
}
