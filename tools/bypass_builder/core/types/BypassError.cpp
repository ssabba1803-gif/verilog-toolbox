#include "types/BypassTypes.h"
#include <QStringList>

namespace bypass {
namespace {

QString whereOf(const SourceError& e) {
  QString where = e.file;
  if (e.row > 0) { where += QString(" %1행").arg(e.row); }
  if (e.row > 0 && !e.column.isEmpty()) {
    where += QString(" %1열").arg(e.column);
  }
  return where;
}

}  // namespace

QString SourceError::toText() const {
  return toolbox::formatError(target, whereOf(*this), cause, action);
}

QString BypassResult::errorText() const {
  QStringList lines;
  for (const SourceError& e : errors) { lines << e.toText(); }
  return lines.join("\n\n");
}

}  // namespace bypass
