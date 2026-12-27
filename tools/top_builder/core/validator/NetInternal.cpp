#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

void addNetError(QVector<SourceError>& errors, const QString& file, int row,
                 const char* col, const QString& cause,
                 const QString& action, toolbox::ErrorTarget target) {
  SourceError e;
  e.file = file;
  e.row = row;
  e.column = QString::fromLatin1(col);
  e.cause = cause;
  e.action = action;
  e.target = target;
  errors.append(e);
}

int countSubDir(const NetInfo& net, const QString& dir) {
  int n = 0;
  for (const NetUse& use : net.uses) {
    if (use.subDirection == dir) { n += 1; }
  }
  return n;
}

void reportAtFirst(const NetInfo& net, QVector<SourceError>& errors,
                   const QString& cause, const QString& action,
                   toolbox::ErrorTarget target) {
  if (net.uses.isEmpty()) { return; }
  const NetUse& use = net.uses.first();
  addNetError(errors, use.fileName, use.excelRow, "D", cause, action, target);
}

}  // namespace netdetail
}  // namespace top
