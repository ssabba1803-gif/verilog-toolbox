#include "parser/StubScan.h"

namespace stub {
namespace {

bool isDirectiveLine(const QString& t) {
  return t.startsWith(QStringLiteral("`define")) ||
         t.startsWith(QStringLiteral("`timescale")) ||
         t.startsWith(QStringLiteral("`default_nettype")) ||
         t.startsWith(QStringLiteral("`include"));
}

}  // namespace

QStringList directivePreamble(const QString& original, int endPos) {
  QStringList out;
  const int n = qMin(endPos, static_cast<int>(original.size()));
  if (n <= 0) { return out; }
  const QStringList lines = original.left(n).split(QLatin1Char('\n'));
  bool cont = false;
  for (const QString& raw : lines) {
    QString line = raw;
    if (line.endsWith(QLatin1Char('\r'))) { line.chop(1); }
    const QString t = line.trimmed();
    if (!cont && !isDirectiveLine(t)) { continue; }
    out << t;
    cont = t.endsWith(QLatin1Char('\\'));
  }
  return out;
}

QString takeRangePrefix(const QString& text, QString& rest) {
  rest = text.trimmed();
  if (!rest.startsWith(QLatin1Char('['))) { return QString(); }
  int end = 0;
  while (end < rest.size() && rest.at(end) == QLatin1Char('[')) {
    const int close = rest.indexOf(QLatin1Char(']'), end);
    if (close < 0) { break; }
    end = close + 1;
    while (end < rest.size() && rest.at(end) == QLatin1Char(' ')) {
      end += 1;
    }
  }
  if (end == 0) { return QString(); }
  const QString range = rest.left(end).trimmed();
  rest = rest.mid(end).trimmed();
  return range;
}

}  // namespace stub
