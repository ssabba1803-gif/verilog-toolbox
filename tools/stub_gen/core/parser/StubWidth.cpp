#include "parser/StubWidth.h"
#include "parser/StubText.h"

namespace stub {
namespace {

bool isWrapped(const QString& e) {
  if (!e.startsWith(QLatin1Char('(')) || !e.endsWith(QLatin1Char(')'))) {
    return false;
  }
  return findMatchParen(e, 0) == e.size() - 1;
}

bool splitBinary(const QString& e, QChar op, QString& left, QString& right) {
  int depth = 0;
  for (int i = e.size() - 1; i >= 0; --i) {
    const QChar c = e.at(i);
    if (c == QLatin1Char(')') || c == QLatin1Char(']') ||
        c == QLatin1Char('}')) {
      depth += 1;
    }
    if (c == QLatin1Char('(') || c == QLatin1Char('[') ||
        c == QLatin1Char('{')) {
      depth -= 1;
    }
    if (depth == 0 && c == op && i > 0) {
      left = e.left(i);
      right = e.mid(i + 1);
      return true;
    }
  }
  return false;
}

}  // namespace

bool evalConst(const QString& expr, const QHash<QString, int>& params,
               int& out) {
  const QString e = expr.trimmed();
  if (e.isEmpty()) { return false; }
  if (isWrapped(e)) {
    return evalConst(e.mid(1, e.size() - 2), params, out);
  }
  bool ok = false;
  const int v = e.toInt(&ok, 10);
  if (ok) {
    out = v;
    return true;
  }
  const bool hex = e.startsWith(QStringLiteral("0x"), Qt::CaseInsensitive);
  const int h = hex ? e.mid(2).toInt(&ok, 16) : 0;
  if (hex && ok) {
    out = h;
    return true;
  }
  if (params.contains(e)) {
    out = params.value(e);
    return true;
  }
  QString l;
  QString r;
  int a = 0;
  int b = 0;
  if (splitBinary(e, QLatin1Char('+'), l, r) &&
      evalConst(l, params, a) && evalConst(r, params, b)) {
    out = a + b;
    return true;
  }
  if (splitBinary(e, QLatin1Char('-'), l, r) &&
      evalConst(l, params, a) && evalConst(r, params, b)) {
    out = a - b;
    return true;
  }
  if (splitBinary(e, QLatin1Char('*'), l, r) &&
      evalConst(l, params, a) && evalConst(r, params, b)) {
    out = a * b;
    return true;
  }
  if (splitBinary(e, QLatin1Char('/'), l, r) &&
      evalConst(l, params, a) && evalConst(r, params, b) && b != 0) {
    out = a / b;
    return true;
  }
  return false;
}


}  // namespace stub
