#include <QRegularExpression>
#include "parser/StubPort.h"
#include "parser/StubText.h"
#include "parser/StubWidth.h"

namespace stub {

QString firstIdent(const QString& s) {
  static const QRegularExpression re(
      QStringLiteral("^([A-Za-z_][A-Za-z0-9_$]*)"));
  const QRegularExpressionMatch m = re.match(s.trimmed());
  return m.hasMatch() ? m.captured(1) : QString();
}

void collectParams(const QString& list, QHash<QString, int>& params) {
  for (const QString& raw : splitTopLevel(list, QLatin1Char(','))) {
    QString chunk = squeeze(raw);
    chunk.remove(QLatin1Char(';'));
    for (const QString& kw :
         {QStringLiteral("localparam"), QStringLiteral("parameter")}) {
      if (chunk.startsWith(kw + QLatin1Char(' '))) {
        chunk = chunk.mid(kw.size() + 1).trimmed();
      }
    }
    const int eq = chunk.indexOf(QLatin1Char('='));
    if (eq <= 0) { continue; }
    const QString left = chunk.left(eq).trimmed();
    const QString value = chunk.mid(eq + 1).trimmed();
    static const QRegularExpression idRe(
        QStringLiteral("([A-Za-z_][A-Za-z0-9_$]*)\\s*$"));
    const QRegularExpressionMatch m = idRe.match(left);
    if (!m.hasMatch()) { continue; }
    int v = 0;
    if (evalConst(value, params, v)) { params.insert(m.captured(1), v); }
  }
}

void collectBodyDecls(const QString& body, QHash<QString, int>& params,
                      QStringList& decls) {
  static const QRegularExpression re(QStringLiteral(
      "(?:^|[;\\n])\\s*((?:localparam|parameter)\\b[^;]*);"));
  auto it = re.globalMatch(body);
  while (it.hasNext()) {
    const QRegularExpressionMatch m = it.next();
    const QString stmt = squeeze(m.captured(1));
    if (stmt.isEmpty()) { continue; }
    decls << stmt + QLatin1Char(';');
    collectParams(stmt, params);
  }
}

}  // namespace stub
