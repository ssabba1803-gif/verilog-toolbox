#include "parser/RowValidator.h"
#include "parser/RowInternal.h"

namespace top {
namespace rowdetail {

void addRowError(QVector<SourceError>& errors, const QString& file, int row,
                 const char* col, const QString& cause,
                 const QString& action) {
  SourceError e;
  e.file = file;
  e.row = row;
  e.column = QString::fromLatin1(col);
  e.cause = cause;
  e.action = action;
  errors.append(e);
}

}  // namespace rowdetail

void validateRow(InputRow& row, const QString& fileName,
                 QVector<SourceError>& errors) {
  using rowdetail::checkDirection;
  bool ok = checkDirection(row, fileName, errors);
  ok = rowdetail::checkBitDepth(row, fileName, errors) && ok;
  ok = rowdetail::checkSignal(row, fileName, errors) && ok;
  ok = rowdetail::checkTopSide(row, fileName, errors) && ok;
  row.valid = ok;
}

bool validateRowWithoutTop(InputRow& row, const QString& fileName,
                           QVector<SourceError>& errors) {
  bool ok = rowdetail::checkDirection(row, fileName, errors);
  ok = rowdetail::checkBitDepth(row, fileName, errors) && ok;
  ok = rowdetail::checkSignal(row, fileName, errors) && ok;
  return ok;
}

}  // namespace top
