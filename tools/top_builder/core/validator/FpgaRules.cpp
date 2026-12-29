#include "validator/FpgaRules.h"
#include "parser/TokenRules.h"
#include "parser/VerilogKeywords.h"

namespace top {

bool condConnectsNet(const InputRow& row) {
  return row.cond.onKind == 3 && !row.cond.onNet.isEmpty();
}

bool isAutoResetReg(const InputRow& row, int* digitOut) {
  if (!condConnectsNet(row) || row.isBaseAbsent) { return false; }
  if (!row.isNet || row.sliced || row.hasIndexPlaceholder) { return false; }
  const QString base = row.topNet.trimmed();
  if (!isVerilogIdentifier(base)) { return false; }
  const QString on = row.cond.onNet.trimmed();
  if (on.size() != base.size() + 1) { return false; }
  if (!on.startsWith(base)) { return false; }
  const QChar d = on.at(on.size() - 1);
  if (d < QLatin1Char('1') || d > QLatin1Char('4')) { return false; }
  if (digitOut != nullptr) { *digitOut = d.digitValue(); }
  return true;
}

}  // namespace top
