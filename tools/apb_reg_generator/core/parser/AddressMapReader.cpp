#include "parser/AddressMapReader.h"

#ifndef APB_HAS_OPENXLSX
namespace apb {
bool AddressMapReader::read(const QString&, MapDocument&, QString& error) {
  error = "OpenXLSX v0.3.2가 반입되지 않아 이 빌드에서는 Excel을 열 수 "
          "없습니다.";
  return false;
}
}  // namespace apb
#else
#include <QFile>
#include <OpenXLSX.hpp>
#include <exception>
#include "parser/AddressSheetReader.h"
#include "parser/ConnectionSheetReader.h"
#include "parser/ReadablePath.h"

namespace apb {
namespace {

QString openErrorMessage(const QString& what) {
  if (!what.contains(QLatin1String("Unknown string type"))) {
    return QString("Excel 파일을 열지 못했습니다: %1").arg(what);
  }
  return QString("Excel 파일을 열지 못했습니다: %1. 이 파일은 inlineStr "
                 "형식 문자열을 씁니다. Excel에서 열어 다시 저장한 뒤 "
                 "시도해 주세요.")
      .arg(what);
}

bool readSheets(OpenXLSX::XLDocument& doc, MapDocument& out, QString& error) {
  auto wb = doc.workbook();
  if (!wb.worksheetExists("Address Map")) {
    error = "'Address Map' 시트가 없습니다. 템플릿을 사용해 주세요.";
    return false;
  }
  if (!wb.worksheetExists("Signal Connection")) {
    error = "'Signal Connection' 시트가 없습니다. 템플릿을 사용해 주세요.";
    return false;
  }
  auto addressSheet = wb.worksheet("Address Map");
  AddressSheetReader::read(addressSheet, out);
  auto connectionSheet = wb.worksheet("Signal Connection");
  ConnectionSheetReader::read(connectionSheet, out);
  return true;
}

}  // namespace

bool AddressMapReader::read(const QString& filePath, MapDocument& out,
                            QString& error) {
  out = MapDocument();
  out.filePath = filePath;
  QString openPath, tempCopy, err;
  if (!resolveApbReadablePath(filePath, openPath, tempCopy, err)) {
    error = err;
    return false;
  }
  bool ok = false;
  try {
    OpenXLSX::XLDocument doc;
    doc.open(openPath.toUtf8().toStdString());
    ok = readSheets(doc, out, error);
    doc.close();
  } catch (const std::exception& ex) {
    error = openErrorMessage(QString::fromUtf8(ex.what()));
    ok = false;
  } catch (...) {
    error = QString("Excel 파일을 열지 못했습니다(알 수 없는 오류).");
    ok = false;
  }
  if (!tempCopy.isEmpty()) { QFile::remove(tempCopy); }
  if (ok) { out.loaded = true; }
  return ok;
}

}  // namespace apb
#endif
