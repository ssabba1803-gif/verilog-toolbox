#include "exporter/TemplateWriter.h"
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QUuid>
#include "exporter/TemplateInternal.h"

#ifdef BP_HAS_XLSXWRITER
namespace bypass {

bool writeTemplateXlsx(const QString& path, const Design* design,
                       QString& error) {
  error.clear();
  if (path.isEmpty()) {
    error = "저장할 템플릿 경로가 비어 있습니다.";
    return false;
  }
  const QString tempPath = QDir::tempPath() +
      QString("/vt_bypass_tpl_%1.xlsx")
          .arg(QUuid::createUuid().toString(QUuid::Id128));
  if (!tpldetail::writeBook(tempPath, design, error)) { return false; }
  QFile in(tempPath);
  const bool readOk = in.open(QIODevice::ReadOnly);
  const QByteArray data = readOk ? in.readAll() : QByteArray();
  in.close();
  QFile::remove(tempPath);
  if (!readOk || data.isEmpty()) {
    error = "임시 Excel 파일을 읽지 못했습니다.";
    return false;
  }
  QSaveFile out(path);
  if (!out.open(QIODevice::WriteOnly) ||
      out.write(data) != data.size() || !out.commit()) {
    error = "템플릿 파일을 저장하지 못했습니다: " + out.errorString();
    return false;
  }
  return true;
}

}  // namespace bypass
#else
namespace bypass {
bool writeTemplateXlsx(const QString&, const Design*, QString& error) {
  error = "libxlsxwriter가 반입되지 않아 템플릿을 저장할 수 없습니다.";
  return false;
}
}  // namespace bypass
#endif
