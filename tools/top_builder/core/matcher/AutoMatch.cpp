#include "matcher/AutoMatch.h"
#include <QMap>
#include "matcher/AutoMatchInternal.h"

namespace top {
namespace {

using matchdetail::RowRef;

void processGroup(const QString& signal, const QVector<RowRef>& refs,
                  QVector<ModuleSource>& modules, AutoMatchSummary& out) {
  int blanks = 0;
  for (const RowRef& ref : refs) {
    if (modules.at(ref.mod).rows.at(ref.row).autoFill) { ++blanks; }
  }
  if (blanks == 0) { return; }
  QString type;
  const QString reason =
      matchdetail::classifyGroup(refs, modules, type);
  if (!reason.isEmpty()) {
    out.unresolved += blanks;
    out.notes << QString("'%1': %2").arg(signal, reason);
    return;
  }
  for (const RowRef& ref : refs) {
    const InputRow& row = modules.at(ref.mod).rows.at(ref.row);
    if (row.autoFill) { continue; }
    if (!row.valid || row.topNet != signal || row.topType != type) {
      out.unresolved += blanks;
      out.notes << QString("'%1': 이미 채워진 행과 값이 달라 건너뜀")
                       .arg(signal);
      return;
    }
  }
  for (const RowRef& ref : refs) {
    InputRow& row = modules[ref.mod].rows[ref.row];
    if (!row.autoFill) { continue; }
    row.topNet = signal;
    row.topType = type;
    out.matched += 1;
  }
}

}  // namespace

AutoMatchSummary applyAutoMatch(QVector<ModuleSource>& modules) {
  AutoMatchSummary out;
  QMap<QString, QVector<RowRef>> groups;
  for (int m = 0; m < modules.size(); ++m) {
    const ModuleSource& mod = modules.at(m);
    for (int r = 0; r < mod.rows.size(); ++r) {
      const InputRow& row = mod.rows.at(r);
      if (!row.valid || row.signal.isEmpty()) { continue; }
      groups[row.signal].append(RowRef{m, r});
    }
  }
  for (auto it = groups.constBegin(); it != groups.constEnd(); ++it) {
    processGroup(it.key(), it.value(), modules, out);
  }
  return out;
}

}  // namespace top
