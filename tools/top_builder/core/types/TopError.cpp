#include "types/TopError.h"
#include "ErrorHint.h"

namespace top {
namespace {

QString columnSuffix(const QString& column) {
  if (column.isEmpty()) { return QString(); }
  return QString(" %1열").arg(column);
}

toolbox::ErrorTarget targetFor(const QString& cause) {
  if (cause.contains("260") || cause.contains("권한") ||
      cause.contains("열려")) {
    return toolbox::ErrorTarget::Environment;
  }
  if (cause.contains("모듈명") || cause.contains("Top 이름")) {
    return toolbox::ErrorTarget::Settings;
  }
  return toolbox::ErrorTarget::ExcelFile;
}

}  // namespace

QString SourceError::whereText() const {
  if (row <= 0) { return file; }
  return file + QString(" %1행").arg(row) + columnSuffix(column);
}

QString SourceError::toText() const {
  return QString("%1 [%2] 원인: %3 | 해결: %4")
      .arg(toolbox::errorBadge(targetFor(cause)), whereText(), cause, action);
}

}  // namespace top
