#include "parser/WidthEvalInternal.h"

namespace bypass {
namespace wdetail {
namespace {

bool isDigit(QChar c) {
  return c >= QLatin1Char('0') && c <= QLatin1Char('9');
}

bool isNameStart(QChar c) {
  return c.isLetter() || c == QLatin1Char('_') || c == QLatin1Char('$');
}

bool isNameChar(QChar c) {
  return c.isLetterOrNumber() || c == QLatin1Char('_') || c == QLatin1Char('$');
}

bool isOpChar(QChar c) {
  return c == QLatin1Char('+') || c == QLatin1Char('-') ||
         c == QLatin1Char('*') || c == QLatin1Char('/') ||
         c == QLatin1Char('(') || c == QLatin1Char(')');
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
      while (i < n && isNameChar(s.at(i))) { ++i; }
      Tok t;
      t.text = s.mid(st, i - st);
      t.ident = true;
      out.append(t);
      continue;
    }
    if (!isOpChar(c)) { return false; }
    Tok t;
    t.op = c;
    t.text = QString(c);
    out.append(t);
    ++i;
  }
  return true;
}

}  // namespace wdetail

WidthValue evalWidthExpr(const QString& expr,
                         const QMap<QString, qlonglong>& vars) {
  QVector<wdetail::Tok> toks;
  if (!wdetail::tokenize(expr.trimmed(), toks) || toks.isEmpty()) {
    return WidthValue();
  }
  wdetail::Parser parser(toks, vars);
  return parser.parse();
}

}  // namespace bypass
