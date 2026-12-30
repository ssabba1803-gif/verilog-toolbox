#include "parser/StubText.h"

namespace stub {

QString maskComments(const QString& text) {
  QString out = text;
  int state = 0;
  const int n = text.size();
  for (int i = 0; i < n; ++i) {
    const QChar c = text.at(i);
    const QChar nx = i + 1 < n ? text.at(i + 1) : QChar();
    const bool slash = c == QLatin1Char('/');
    if (state == 0 && slash && nx == QLatin1Char('/')) {
      state = 1;
      out[i] = QLatin1Char(' ');
      out[i + 1] = QLatin1Char(' ');
      ++i;
      continue;
    }
    if (state == 0 && slash && nx == QLatin1Char('*')) {
      state = 2;
      out[i] = QLatin1Char(' ');
      out[i + 1] = QLatin1Char(' ');
      ++i;
      continue;
    }
    if (state == 1 && c == QLatin1Char('\n')) { state = 0; continue; }
    if (state == 1) {
      out[i] = QLatin1Char(' ');
      continue;
    }
    const bool blockEnd = state == 2 && c == QLatin1Char('*') &&
                          nx == QLatin1Char('/');
    if (blockEnd) {
      out[i] = QLatin1Char(' ');
      out[i + 1] = QLatin1Char(' ');
      ++i;
      state = 0;
      continue;
    }
    if (state == 2 && c != QLatin1Char('\n')) {
      out[i] = QLatin1Char(' ');
    }
  }
  return out;
}

QStringList splitTopLevel(const QString& text, QChar sep) {
  QStringList out;
  QString cur;
  int depth = 0;
  for (const QChar c : text) {
    if (c == QLatin1Char('(') || c == QLatin1Char('[') ||
        c == QLatin1Char('{')) {
      depth += 1;
    }
    if (c == QLatin1Char(')') || c == QLatin1Char(']') ||
        c == QLatin1Char('}')) {
      depth -= 1;
    }
    if (c == sep && depth == 0) {
      out << cur;
      cur.clear();
      continue;
    }
    cur += c;
  }
  out << cur;
  return out;
}

QString squeeze(const QString& s) {
  return s.simplified();
}

int findMatchParen(const QString& masked, int openPos) {
  if (openPos < 0 || openPos >= masked.size()) { return -1; }
  if (masked.at(openPos) != QLatin1Char('(')) { return -1; }
  int depth = 0;
  for (int i = openPos; i < masked.size(); ++i) {
    const QChar c = masked.at(i);
    if (c == QLatin1Char('(')) { depth += 1; }
    if (c == QLatin1Char(')')) { depth -= 1; }
    if (depth == 0) { return i; }
  }
  return -1;
}

bool isIdent(const QString& s) {
  if (s.isEmpty()) { return false; }
  const QChar c0 = s.at(0);
  const bool startOk = c0.isLetter() || c0 == QLatin1Char('_');
  if (!startOk) { return false; }
  for (int i = 1; i < s.size(); ++i) {
    const QChar c = s.at(i);
    const bool ok = c.isLetterOrNumber() || c == QLatin1Char('_') ||
                    c == QLatin1Char('$');
    if (!ok) { return false; }
  }
  return true;
}

QString stripBrackets(const QString& s) {
  QString t = s.trimmed();
  if (t.startsWith(QLatin1Char('['))) { t.remove(0, 1); }
  if (t.endsWith(QLatin1Char(']'))) { t.chop(1); }
  return t.trimmed();
}

}  // namespace stub
