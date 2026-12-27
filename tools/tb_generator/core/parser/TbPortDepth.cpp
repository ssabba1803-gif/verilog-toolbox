#include "parser/TbPortDepth.h"
#include <QStringList>

namespace tb {
namespace {

bool digitsOnly(const QString& s) {
  if (s.isEmpty() || s.size() > 6) { return false; }
  for (const QChar c : s) {
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

bool parseRange(const QString& text, int& width) {
  QString body = text;
  if (body.startsWith(QLatin1Char('[')) && body.endsWith(QLatin1Char(']'))) {
    body = body.mid(1, body.size() - 2);
  }
  if (!body.contains(QLatin1Char(':'))) { return false; }
  const QStringList parts = body.split(QLatin1Char(':'));
  if (parts.size() != 2) { return false; }
  const QString hi = parts.at(0).trimmed();
  const QString lo = parts.at(1).trimmed();
  if (!digitsOnly(hi) || !digitsOnly(lo)) { return false; }
  const int msb = hi.toInt();
  const int lsb = lo.toInt();
  if (msb < lsb) { return false; }
  width = msb - lsb + 1;
  return true;
}

bool parseNumber(const QString& t, int& width) {
  const int v = t.toInt();
  if (v < 1 || v > 65536) { return false; }
  width = v;
  return true;
}

}  // namespace

bool parseBitDepth(const QString& text, int& width, bool& widthKnown,
                   QString& widthExpr) {
  const QString t = text.trimmed();
  widthKnown = true;
  widthExpr.clear();
  if (t.isEmpty()) { return false; }
  if (digitsOnly(t)) { return parseNumber(t, width); }
  if (parseRange(t, width)) { return true; }
  widthKnown = false;
  widthExpr = t;
  return true;
}

}  // namespace tb
