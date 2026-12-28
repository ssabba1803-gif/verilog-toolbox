#include "validator/ConcatValidator.h"
#include "validator/ConcatInternal.h"

namespace top {
namespace concatdetail {

void addConcatError(QVector<SourceError>& errors, const QString& file, int row,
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

namespace {
bool portDeclared(const ModuleSource& m, const QString& port) {
  for (const InputRow& row : m.rows) {
    if (row.isConcat && row.signal == port) { return true; }
  }
  return false;
}

void checkOrphans(const ModuleSource& m, QVector<SourceError>& errors) {
  for (const ConcatRow& c : m.concatRows) {
    if (portDeclared(m, c.port)) { continue; }
    addConcatError(errors, m.fileName, c.excelRow, "A",
        QString("연접 분해 시트 %1행: 포트 '%2'에 해당하는 Top Type=concat "
                "행이 없습니다.").arg(c.excelRow).arg(c.port),
        "Ports 시트의 Signal Name과 Port 열을 같게 맞추세요.");
  }
}
}  // namespace

void validateModuleConcat(const ModuleSource& m,
                          QVector<SourceError>& errors) {
  for (const InputRow& row : m.rows) {
    if (!row.isConcat) { continue; }
    checkPortConcat(m, row, errors);
  }
  checkOrphans(m, errors);
}

}  // namespace concatdetail

void validateConcatRows(QVector<ModuleSource>& modules,
                        QVector<SourceError>& errors) {
  for (const ModuleSource& m : modules) {
    concatdetail::validateModuleConcat(m, errors);
  }
}

}  // namespace top
