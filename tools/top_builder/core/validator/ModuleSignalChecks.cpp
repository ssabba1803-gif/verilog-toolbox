#include "validator/ModuleSignalChecks.h"
#include <QSet>
#include "validator/ModuleSignalInternal.h"

namespace top {
namespace mscdetail {

void addSignalError(QVector<SourceError>& errors, const QString& file,
                    int row, const QString& cause, const QString& action) {
  SourceError e;
  e.file = file;
  e.row = row;
  e.column = QStringLiteral("C");
  e.cause = cause;
  e.action = action;
  errors.append(e);
}

// 한 파일 안에서 같은 서브모듈 포트가 두 번 나오면 인스턴스 연결에 .port가
// 중복되어 Verilog가 성립하지 않는다.
void checkDuplicateSignals(const ModuleSource& m,
                           QVector<SourceError>& errors) {
  QSet<QString> seen;
  for (const InputRow& r : m.rows) {
    if (!r.valid) { continue; }
    if (!seen.contains(r.signal)) { seen.insert(r.signal); continue; }
    addSignalError(errors, m.fileName, r.excelRow,
        QString("Signal Name '%1'이(가) 이 파일에서 중복됩니다.")
            .arg(r.signal),
        "서브모듈 포트마다 한 행씩만 적으세요.");
  }
}

}  // namespace mscdetail

void checkModuleSignals(const QVector<ModuleSource>& modules,
                        QVector<SourceError>& errors) {
  for (const ModuleSource& m : modules) {
    mscdetail::checkDuplicateSignals(m, errors);
  }
  mscdetail::checkSameModulePorts(modules, errors);
}

}  // namespace top
