#include "backend/TopExcelSaveUtil.h"
#include <QDir>
#include <QFileInfo>
#include "ErrorHint.h"

namespace topsave {
namespace saveutil {

QString sourcePathOf(const top::BuildResult& last, const QString& folder,
                     const QString& file) {
  for (const top::ModuleSource& def : last.sources) {
    if (def.fileName == file && !def.filePath.isEmpty()) {
      return def.filePath;
    }
  }
  return QDir(folder).filePath(file);
}

QString failureText(const QString& fileName, const QString& err) {
  toolbox::ErrorTarget target = toolbox::ErrorTarget::ExcelFile;
  if (err.contains("권한") || err.contains("읽기 전용") ||
      err.contains("경로") || err.contains("폴더") ||
      err.contains("임시") || err.contains("백업")) {
    target = toolbox::ErrorTarget::Environment;
  }
  return toolbox::formatError(target, fileName, err,
      "Excel에서 파일을 닫고, 읽기 전용이 아닌지와 쓰기 권한을 확인한 뒤 "
      "다시 [수정 Excel 저장]을 누르세요.");
}

QString targetForFile(const QString& spec, bool asCopy, int fileCount,
                      const QString& sourcePath, const QString& fileName) {
  if (!asCopy) { return sourcePath; }
  if (fileCount == 1 &&
      QFileInfo(spec).suffix().toLower() == QLatin1String("xlsx")) {
    return spec;
  }
  return QDir(spec).filePath(fileName);
}

}  // namespace saveutil

namespace {
QString shortList(const QStringList& names) {
  QStringList shown;
  for (int i = 0; i < names.size() && i < 3; ++i) {
    shown << QFileInfo(names.at(i)).fileName();
  }
  if (names.size() > 3) { shown << QString("외 %1개").arg(names.size() - 3); }
  return shown.join(", ");
}
}  // namespace

int countEditedRows(const top::RowEditMap& edits) {
  int n = 0;
  for (const top::FileRowEdits& f : edits) { n += static_cast<int>(f.size()); }
  return n;
}

QString buildSaveStatus(const SaveSummary& sum, bool asCopy,
                        int remainingEdits) {
  if (sum.files == 0) { return QString(); }
  QStringList parts;
  parts << QString("%1 완료: %2개 파일 · %3행")
               .arg(asCopy ? "다른 이름으로 저장" : "수정 Excel 저장")
               .arg(sum.files).arg(sum.rows);
  if (!sum.backups.isEmpty()) {
    parts << QString("백업 .bak %1개").arg(sum.backups.size());
  }
  if (remainingEdits > 0) {
    parts << QString("저장 못 한 수정 %1행 남음").arg(remainingEdits);
  }
  parts << "(" + shortList(sum.savedNames) + ")";
  return parts.join(" · ");
}

}  // namespace topsave
