#include "builder/RowEditApply.h"
#include "parser/RowValidator.h"

namespace top {
namespace {

bool sameError(const SourceError& e, const QString& file, int row) {
  return e.file == file && e.row == row;
}

void removeRowErrors(QVector<SourceError>& errors, const QString& file,
                     int row) {
  QVector<SourceError> kept;
  for (const SourceError& e : errors) {
    if (!sameError(e, file, row)) { kept.append(e); }
  }
  errors = kept;
}

void resetRowValidation(InputRow& row) {
  row.valid = false;
  row.isNet = false;
  row.isNc = false;
  row.isConst = false;
  row.netBase.clear();
  row.sliced = false;
  row.sliceHi = 0;
  row.sliceLo = 0;
  row.hasIndexPlaceholder = false;
}

void applyOne(InputRow& row, const QString& file, const RowEdit& edit,
              QVector<SourceError>& errors) {
  removeRowErrors(errors, file, row.excelRow);
  row.topNet = edit.topNet.trimmed();
  row.topType = edit.topType.trimmed();
  row.edited = true;
  resetRowValidation(row);
  validateRow(row, file, errors);
}

}  // namespace

void applyRowEdits(QVector<ModuleSource>& defs, const RowEditMap& edits,
                   QVector<SourceError>& errors) {
  for (ModuleSource& def : defs) {
    const FileRowEdits fileEdits = edits.value(def.fileName);
    if (fileEdits.isEmpty()) { continue; }
    for (InputRow& row : def.rows) {
      const auto it = fileEdits.constFind(row.excelRow);
      if (it == fileEdits.constEnd()) { continue; }
      applyOne(row, def.fileName, it.value(), errors);
    }
  }
}

void pruneNoopEdit(RowEditMap& edits, const QString& file, int row) {
  const auto fit = edits.find(file);
  if (fit == edits.end()) { return; }
  const auto rit = fit.value().find(row);
  if (rit == fit.value().end()) { return; }
  const RowEdit& e = rit.value();
  if (e.topNet.trimmed() == e.origNet.trimmed() &&
      e.topType.trimmed() == e.origType.trimmed()) {
    fit.value().erase(rit);
  }
  if (fit.value().isEmpty()) { edits.erase(fit); }
}

}  // namespace top
