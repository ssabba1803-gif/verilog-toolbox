#include "diff/MapDiff.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "diff/MapDiffInternal.h"
#include "parser/AddressMapReader.h"
#include "validator/ValidationRunner.h"

namespace apb {
namespace {

bool readAndValidate(const QString& path, const QString& label,
                     const QString& moduleName, MapDocument& doc,
                     ValidationResult& result, QString& error) {
  QString readError;
  if (!AddressMapReader::read(path, doc, readError)) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile,
        QString("%1 %2").arg(label, QFileInfo(path).fileName()), readError,
        "파일이 있는지, Excel에서 저장한 올바른 .xlsx인지 확인하세요.");
    return false;
  }
  result = ValidationRunner::run(doc, moduleName);
  if (result.ok()) { return true; }
  error = mapdiff::validationErrorText(
      result.errors, QString("%1 %2").arg(label, QFileInfo(path).fileName()));
  return false;
}

}  // namespace

MapDiffResult MapDiff::compareFiles(const QString& oldPath,
                                    const QString& newPath,
                                    const QString& moduleName) {
  MapDiffResult res;
  res.oldFile = oldPath;
  res.newFile = newPath;
  if (oldPath.trimmed().isEmpty() || newPath.trimmed().isEmpty()) {
    res.error = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "맵 비교",
        "예전 맵 파일과 새 맵 파일을 둘 다 골라야 합니다.",
        "'예전 맵 선택'과 '새 맵 선택'에서 .xlsx 파일을 하나씩 고르세요.");
    return res;
  }
  const QString mod = moduleName.trimmed().isEmpty()
                          ? QStringLiteral("apb_reg_map")
                          : moduleName.trimmed();
  MapDocument oldDoc;
  MapDocument newDoc;
  ValidationResult oldR;
  ValidationResult newR;
  QString err;
  if (!readAndValidate(oldPath, "예전 맵", mod, oldDoc, oldR, err)) {
    res.error = err;
    return res;
  }
  if (!readAndValidate(newPath, "새 맵", mod, newDoc, newR, err)) {
    res.error = err;
    return res;
  }
  const QMap<QString, mapdiff::SignalMap> oldSnap =
      mapdiff::snapshot(oldR.design);
  const QMap<QString, mapdiff::SignalMap> newSnap =
      mapdiff::snapshot(newR.design);
  mapdiff::appendSignalEntries(oldSnap, newSnap, oldR.design, newR.design,
                               res.entries, res.summary);
  mapdiff::finishHeaderImpact(oldR.design, newR.design, mod, res.entries,
                              res.summary);
  res.ok = true;
  return res;
}

}  // namespace apb
