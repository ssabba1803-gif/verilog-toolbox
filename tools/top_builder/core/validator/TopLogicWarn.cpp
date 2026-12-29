#include "validator/TopLogicWarn.h"
#include <QRegularExpression>
#include "validator/ClockResetInternal.h"

namespace top {

QString logicNoteMessage(const QString& note) {
  const bool macro = note.contains(QLatin1String("`ifdef")) ||
                     note.contains(QLatin1String("`ifndef")) ||
                     note.contains(QLatin1String("`elsif"));
  if (macro) { return QStringLiteral("매크로 점검 — ") + note; }
  static const QRegularExpression lRe(QStringLiteral("\\bL(\\d+)"));
  const QRegularExpressionMatch lm = lRe.match(note);
  if (lm.hasMatch()) {
    return QStringLiteral("Top 로직 연결 - 원본 L%1 확인").arg(lm.captured(1));
  }
  static const QRegularExpression fRe(
      QStringLiteral("([A-Za-z0-9_.-]+\\.[A-Za-z0-9]+):(\\d+)"));
  const QRegularExpressionMatch fm = fRe.match(note);
  if (fm.hasMatch()) {
    return QStringLiteral("Top 로직 연결 - 원본 %1:%2 확인")
        .arg(fm.captured(1), fm.captured(2));
  }
  return QStringLiteral("Top 로직 연결 - 원본 확인");
}

QVector<LintWarning> checkTopLogicNotes(
    const QVector<ModuleSource>& modules) {
  QVector<LintWarning> out;
  for (const ModuleSource& m : modules) {
    for (const InputRow& row : m.rows) {
      if (row.checkNote.trimmed().isEmpty()) { continue; }
      addLintWarning(out, m, row.excelRow, row.signal,
          logicNoteMessage(row.checkNote),
          QStringLiteral("원본 Top에서 이 로직 연결을 확인하세요."));
    }
  }
  return out;
}

}  // namespace top
