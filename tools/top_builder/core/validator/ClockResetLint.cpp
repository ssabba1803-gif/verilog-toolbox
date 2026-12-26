#include "validator/ClockResetLint.h"
#include <QMap>
#include "validator/ClockResetInternal.h"

namespace top {
namespace {

void checkRow(const ModuleSource& m, const InputRow& row,
              QMap<QString, int>& clockNets, QMap<QString, int>& resetNets,
              QVector<LintWarning>& out) {
  if (!row.valid || !isClockResetName(row.signal)) { return; }
  const bool isClk = isClockName(row.signal);
  const QString kind = isClk ? QStringLiteral("클럭")
                             : QStringLiteral("리셋");
  if (row.isNc) {
    addLintWarning(out, m, row.excelRow, row.signal,
        QString("%1 포트 '%2'이(가) NC에 연결되어 있습니다.")
            .arg(kind, row.signal),
        "배선을 빠뜨린 연결이 아닌지 확인하세요.");
    return;
  }
  if (row.isConst) {
    addLintWarning(out, m, row.excelRow, row.signal,
        QString("%1 포트 '%2'이(가) 상수(%3)에 고정되어 있습니다.")
            .arg(kind, row.signal, row.topNet),
        "리셋/클럭을 상수에 묶는 것이 의도인지 확인하세요.");
    return;
  }
  if (!row.isNet) { return; }
  if (row.direction == QLatin1String("output") ||
      row.topType == QLatin1String("output")) {
    addLintWarning(out, m, row.excelRow, row.signal,
        QString("%1 이름의 포트 '%2'이(가) output에 연결되어 있습니다.")
            .arg(kind, row.signal),
        "클럭/리셋은 보통 input으로 받습니다. 방향과 Top Type을 확인하세요.");
  }
  QMap<QString, int>& target = isClk ? clockNets : resetNets;
  if (!target.contains(row.topNet)) {
    target.insert(row.topNet, row.excelRow);
  }
}

}  // namespace

QVector<LintWarning> checkClockResetLint(
    const QVector<ModuleSource>& modules) {
  QVector<LintWarning> out;
  for (const ModuleSource& m : modules) {
    QMap<QString, int> clockNets;
    QMap<QString, int> resetNets;
    for (const InputRow& row : m.rows) {
      checkRow(m, row, clockNets, resetNets, out);
    }
    checkLintMixed(m, clockNets, QStringLiteral("클럭"), out);
    checkLintMixed(m, resetNets, QStringLiteral("리셋"), out);
  }
  return out;
}

}  // namespace top
