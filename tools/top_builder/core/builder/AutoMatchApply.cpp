#include "builder/AutoMatchApply.h"
#include "matcher/AutoMatch.h"
#include "parser/RowValidator.h"

namespace top {

void applyAutoMatchToModules(QVector<ModuleSource>& defs, BuildResult& res) {
  const AutoMatchSummary summary = applyAutoMatch(defs);
  res.autoMatched = summary.matched;
  res.autoUnresolved = summary.unresolved;
  res.autoNotes = summary.notes;
  for (ModuleSource& mod : defs) {
    for (InputRow& row : mod.rows) {
      if (!row.autoFill) { continue; }
      row.valid = false;
      validateRow(row, mod.fileName, res.errors);
    }
  }
}

}  // namespace top
