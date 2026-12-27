#include "types/TopError.h"
#include "ErrorHint.h"

namespace top {
namespace {

QString columnSuffix(const QString& column) {
  if (column.isEmpty()) { return QString(); }
  return QString(" %1열").arg(column);
}

}  // namespace

QString SourceError::whereText() const {
  if (row <= 0) { return file; }
  return file + QString(" %1행").arg(row) + columnSuffix(column);
}

QString SourceError::toText() const {
  return QString("%1 [%2] 원인: %3 | 해결: %4")
      .arg(toolbox::errorBadge(target), whereText(), cause, action);
}

}  // namespace top
