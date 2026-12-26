#include "parser/TokenRules.h"
#include <QRegularExpression>
#include "parser/VerilogKeywords.h"

namespace top {
namespace {
bool validExprChars(const QString& s) {
  for (const QChar c : s) {
    const ushort u = c.unicode();
    const bool letter = (u >= 'A' && u <= 'Z') || (u >= 'a' && u <= 'z');
    const bool digit = (u >= '0' && u <= '9');
    const bool sym = u == '_' || u == '$' || u == '+' || u == '-' ||
        u == '*' || u == '/' || u == '(' || u == ')' || u == ' ';
    if (!letter && !digit && !sym) { return false; }
  }
  return true;
}

QString stripLeadingZeros(const QString& digits) {
  QString out = digits;
  while (out.size() > 1 && out.startsWith(QLatin1Char('0'))) {
    out.remove(0, 1);
  }
  return out;
}
}  // namespace

bool isAllDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

bool isNcName(const QString& s) {
  return s.compare(QLatin1String("NC"), Qt::CaseInsensitive) == 0;
}

bool isConstLiteral(const QString& s) {
  static const QRegularExpression re(
      QStringLiteral("^(\\d+)?'[bBoOdDhH][0-9a-fA-FxXzZ_]+$"));
  return re.match(s).hasMatch();
}

bool isSimpleName(const QString& s) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_$]*$"));
  return re.match(s).hasMatch();
}

bool bitDepthSyntaxOk(const QString& expr) {
  const QString s = expr.trimmed();
  if (s.isEmpty() || !validExprChars(s)) { return false; }
  if (!isAllDigits(s)) { return true; }
  return s.toLongLong() >= 1;
}

bool sameBitDepth(const QString& a, const QString& b) {
  const QString ta = a.trimmed();
  const QString tb = b.trimmed();
  if (isAllDigits(ta) && isAllDigits(tb)) {
    return stripLeadingZeros(ta) == stripLeadingZeros(tb);
  }
  return ta == tb;
}

QStringList identifiersIn(const QString& expr) {
  static const QRegularExpression re(QStringLiteral(
      "(?<![A-Za-z0-9_$])([A-Za-z_][A-Za-z0-9_]*)"));
  QStringList out;
  auto it = re.globalMatch(expr);
  while (it.hasNext()) {
    const QString name = it.next().captured(1);
    if (isVerilogKeyword(name)) { continue; }
    if (!out.contains(name)) { out.append(name); }
  }
  return out;
}

}  // namespace top
