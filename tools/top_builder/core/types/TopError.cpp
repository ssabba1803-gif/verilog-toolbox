#include "types/TopError.h"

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
  return QString("[%1] 원인: %2 | 조치: %3")
      .arg(whereText(), cause, action);
}

}  // namespace top
