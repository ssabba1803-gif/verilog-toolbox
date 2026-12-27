#include "backend/TopExcelSaveUtil.h"
#include <QFileInfo>
#include "backend/TopExcelSaveInternal.h"
#include "io/EditedWorkbook.h"

namespace topsave {

QString saveAllEdits(const top::BuildResult& last, const QString& folder,
                     top::RowEditMap& edits, const QString& spec,
                     bool asCopy, SaveSummary& sum) {
  sum = SaveSummary();
  const int fileCount = static_cast<int>(edits.size());
  QString firstErr;
  QStringList done;
  for (auto it = edits.constBegin(); it != edits.constEnd(); ++it) {
    if (it.value().isEmpty()) { continue; }
    const QString file = it.key();
    const QString src = saveutil::sourcePathOf(last, folder, file);
    QString target =
        saveutil::targetForFile(spec, asCopy, fileCount, src, file);
    if (asCopy &&
        QFileInfo(target).suffix().toLower() != QLatin1String("xlsx")) {
      target += ".xlsx";
    }
    const bool backup = QFileInfo::exists(target);
    QString backupPath, err;
    const bool ok = top::saveEditedWorkbook(src, target, it.value(), backup,
                                            backupPath, err);
    if (!ok) {
      firstErr = firstErr.isEmpty() ? saveutil::failureText(file, err)
                                     : firstErr;
      continue;
    }
    sum.files += 1;
    sum.rows += static_cast<int>(it.value().size());
    sum.savedNames << target;
    if (!backupPath.isEmpty()) { sum.backups << backupPath; }
    done << file;
  }
  for (const QString& f : done) { edits.remove(f); }
  return firstErr;
}

}  // namespace topsave
