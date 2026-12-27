#include "HierXlsxWriter.h"
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QUuid>

#ifdef HIER_HAS_XLSXWRITER
#include <xlsxwriter.h>

namespace hv {

bool writeReportXlsx(const QString& path, const ReportBook& book,
                     QString& error) {
  error.clear();
  if (path.isEmpty()) {
    error = QStringLiteral("저장할 Excel 경로가 비어 있습니다.");
    return false;
  }
  const QString tempPath = QDir::tempPath() +
      QStringLiteral("/vt_hier_%1.xlsx")
          .arg(QUuid::createUuid().toString(QUuid::Id128));
  ::lxw_workbook* wb = workbook_new(tempPath.toUtf8().constData());
  if (wb == nullptr) {
    error = QStringLiteral("임시 Excel 파일을 만들 수 없습니다.");
    return false;
  }
  int err = 0;
  for (const SheetModel& sheet : book.sheets) {
    if (err != 0) { break; }
    err = writeXlsxSheet(wb, sheet);
  }
  const lxw_error closeErr = workbook_close(wb);
  const int code = err != 0 ? err : static_cast<int>(closeErr);
  if (code != 0) {
    QFile::remove(tempPath);
    error = QStringLiteral("Excel 저장에 실패했습니다(코드 %1).").arg(code);
    return false;
  }
  QFile in(tempPath);
  const bool readOk = in.open(QIODevice::ReadOnly);
  const QByteArray data = readOk ? in.readAll() : QByteArray();
  in.close();
  QFile::remove(tempPath);
  if (!readOk || data.isEmpty()) {
    error = QStringLiteral("임시 Excel 파일을 읽지 못했습니다.");
    return false;
  }
  QSaveFile out(path);
  if (!out.open(QIODevice::WriteOnly) ||
      out.write(data) != data.size() || !out.commit()) {
    error = QStringLiteral("Excel 파일을 저장하지 못했습니다: ") +
            out.errorString();
    return false;
  }
  return true;
}

}  // namespace hv
#else
namespace hv {
bool writeReportXlsx(const QString&, const ReportBook&, QString& error) {
  error = QStringLiteral(
      "libxlsxwriter가 반입되지 않아 Excel을 저장할 수 없습니다.");
  return false;
}
}  // namespace hv
#endif
