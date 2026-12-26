#include "parser/BitDepthInternal.h"

namespace top {
namespace bdexpr {
namespace {

bool isLetter(QChar c) {
  return (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
         (c >= QLatin1Char('a') && c <= QLatin1Char('z'));
}

bool isDigit(QChar c) {
  return c >= QLatin1Char('0') && c <= QLatin1Char('9');
}

bool isNameChar(QChar c) {
  return isLetter(c) || isDigit(c) || c == QLatin1Char('_') ||
         c == QLatin1Char('$');
}

bool isOp(QChar c) {
  return c == QLatin1Char('+') || c == QLatin1Char('-') ||
         c == QLatin1Char('*') || c == QLatin1Char('/') ||
         c == QLatin1Char('(') || c == QLatin1Char(')');
}

bool isNameStart(QChar c) {
  return isLetter(c) || c == QLatin1Char('_') || c == QLatin1Char('$');
}

}  // namespace

bool tokenize(const QString& s, QVector<Tok>& out) {
  int i = 0;
  const int n = static_cast<int>(s.size());
  while (i < n) {
    const QChar c = s.at(i);
    if (c.isSpace()) { ++i; continue; }
    if (isDigit(c)) {
      const int st = i;
      while (i < n && isDigit(s.at(i))) { ++i; }
      Tok t;
      t.text = s.mid(st, i - st);
      t.number = true;
      out.append(t);
      continue;
    }
    if (isNameStart(c)) {
      const int st = i;
      ++i;
      while (i < n && isNameChar(s.at(i))) { ++i; }
      Tok t;
      t.text = s.mid(st, i - st);
      t.ident = true;
      out.append(t);
      continue;
    }
    if (!isOp(c)) { return false; }
    Tok t;
    t.c = c;
    out.append(t);
    ++i;
  }
  return true;
}

}  // namespace bdexpr
}  // namespace top
