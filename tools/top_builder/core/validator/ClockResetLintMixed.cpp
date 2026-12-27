#include "validator/ClockResetInternal.h"
#include <QStringList>

namespace top {

void addLintWarning(QVector<LintWarning>& out, const ModuleSource& m,
                    int excelRow, const QString& signal,
                    const QString& message, const QString& hint) {
  LintWarning w;
  w.file = m.fileName;
  w.row = excelRow;
  w.signal = signal;
  w.message = m.instanceCount > 1
      ? QString("[%1] %2").arg(m.instanceName, message) : message;
  w.hint = hint;
  out.append(w);
}

void checkLintMixed(const ModuleSource& m, const QMap<QString, int>& nets,
                    const QString& kind, QVector<LintWarning>& out) {
  if (nets.size() < 2) { return; }
  QStringList names;
  int firstRow = 0;
  for (auto it = nets.constBegin(); it != nets.constEnd(); ++it) {
    if (names.isEmpty()) { firstRow = it.value(); }
    names << it.key();
  }
  addLintWarning(out, m, firstRow, names.first(),
      QString("한 인스턴스에 서로 다른 %1 네트가 %2개 연결됨: %3")
          .arg(kind).arg(names.size()).arg(names.join(", ")),
      QString("의도한 %1 연결인지 확인하세요. 이름 기반 참고 경고이며 합성·"
              "정밀 CDC 검사를 대신하지 않습니다.").arg(kind));
}

QString LintWarning::whereText() const {
  return row > 0 ? file + QString(" %1행").arg(row) : file;
}

QString LintWarning::toText() const {
  return QString("[경고] %1 · %2: %3 | %4")
      .arg(whereText(), signal.isEmpty() ? QStringLiteral("-") : signal,
           message, hint);
}

}  // namespace top
