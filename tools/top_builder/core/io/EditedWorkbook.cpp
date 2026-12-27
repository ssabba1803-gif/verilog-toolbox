#include "io/EditedWorkbook.h"
#include <QFile>
#include <QFileInfo>
#include "io/EditedWorkbookInternal.h"
#include "io/SafeSaveInternal.h"

#ifndef TOP_HAS_OPENXLSX
namespace top {
namespace editdetail {
bool writeCells(const QString&, const QMap<int, RowEdit>&, QString& error) {
  error = "OpenXLSX가 반입되지 않아 Excel에 수정 값을 저장할 수 없습니다.";
  return false;
}
}  // namespace editdetail
}  // namespace top
#endif

namespace top {

bool saveEditedWorkbook(const QString& sourcePath, const QString& targetPath,
                        const QMap<int, RowEdit>& edits, bool backup,
                        QString& backupPath, QString& error) {
  backupPath.clear();
  error.clear();
  if (edits.isEmpty()) {
    error = "저장할 수정 내용이 없습니다.";
    return false;
  }
  if (!editdetail::checkTarget(sourcePath, targetPath, error)) {
    return false;
  }
  QString workPath;
  if (!editdetail::makeWorkCopy(sourcePath, targetPath, workPath, error)) {
    return false;
  }
  if (!editdetail::writeCells(workPath, edits, error)) {
    QFile::remove(workPath);
    return false;
  }
  const bool needBackup = backup && QFileInfo::exists(targetPath);
  if (needBackup && !editdetail::makeBackup(targetPath, backupPath, error)) {
    QFile::remove(workPath);
    return false;
  }
  if (!savedetail::replaceFile(workPath, targetPath, error)) {
    QFile::remove(workPath);
    return false;
  }
  return true;
}

}  // namespace top
