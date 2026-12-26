#include "builder/AutoMatchApply.h"
#include "matcher/AutoMatch.h"
#include "parser/RowValidator.h"

namespace top {

void applyAutoMatchToBuild(BuildResult& res) {
  const AutoMatchSummary summary = applyAutoMatch(res.modules);
  res.autoMatched = summary.matched;
  res.autoUnresolved = summary.unresolved;
  res.autoNotes = summary.notes;
  for (ModuleSource& mod : res.modules) {
    for (InputRow& row : mod.rows) {
      if (!row.autoFill) { continue; }
      row.valid = false;
      validateRow(row, mod.fileName, res.errors);
    }
  }
}

}  // namespace top
