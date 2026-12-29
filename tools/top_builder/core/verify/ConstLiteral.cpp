#include "verify/ConstLiteral.h"
#include <QChar>
namespace top::verify {
namespace constdetail {
QString bitGroup(QChar c, int bits, bool& ok) {
  ok = true;
  const QChar low = c.toLower();
  if (low == 'x' || low == 'z' || low == '?') {
    return QString(bits, low == '?' ? QChar('x') : low);
  }
  int v = -1;
  if (low >= '0' && low <= '9') { v = low.unicode() - '0'; }
  if (low >= 'a' && low <= 'f') { v = low.unicode() - 'a' + 10; }
  if (v < 0 || v >= (1 << bits)) {
    ok = false;
    return QString();
  }
  QString out;
  for (int i = bits - 1; i >= 0; --i) {
    out += ((v >> i) & 1) ? QLatin1Char('1') : QLatin1Char('0');
  }
  return out;
}
QString decimalBits(const QString& digits, bool& ok) {
  const qulonglong v = digits.toULongLong(&ok);
  if (!ok) { return QString(); }
  if (v == 0) { return QStringLiteral("0"); }
  qulonglong x = v;
  QString out;
  while (x > 0) {
    out.prepend((x & 1ULL) ? QLatin1Char('1') : QLatin1Char('0'));
    x >>= 1;
  }
  return out;
}
QString digitsToBits(QChar base, QString digits, bool& ok) {
  digits.remove(QLatin1Char('_'));
  ok = !digits.isEmpty();
  if (!ok) { return QString(); }
  const QChar b = base.toLower();
  if (b == 'b') { return digits.toLower(); }
  if (b == 'd') { return decimalBits(digits, ok); }
  const int group = (b == 'o') ? 3 : 4;
  QString out;
  for (const QChar c : digits) {
    bool gok = true;
    out += bitGroup(c, group, gok);
    if (!gok) {
      ok = false;
      return QString();
    }
  }
  return out;
}
}  // namespace constdetail
QString normalizeBinDigits(const QString& digits) {
  QString out = digits.trimmed().toLower();
  int i = 0;
  while (i + 1 < out.size() && out.at(i) == QLatin1Char('0')) { ++i; }
  out = out.mid(i);
  return out.isEmpty() ? QStringLiteral("0") : out;
}
ParsedConst parseVerilogConst(const QString& text) {
  ParsedConst res;
  const QString s = text.trimmed();
  const int tick = s.indexOf('\'');
  if (tick < 0 || tick + 1 >= s.size()) { return res; }
  const QString widthText = s.left(tick).trimmed();
  bool widthOk = true;
  const int width = widthText.isEmpty() ? 0 : widthText.toInt(&widthOk);
  if (!widthOk) { return res; }
  int at = tick + 1;
  if (at < s.size() && (s.at(at) == 's' || s.at(at) == 'S')) { ++at; }
  if (at >= s.size()) { return res; }
  bool ok = false;
  QString bits =
      constdetail::digitsToBits(s.at(at), s.mid(at + 1), ok);
  if (!ok) { return res; }
  if (width > bits.size()) {
    bits = QString(width - bits.size(), QLatin1Char('0')) + bits;
  }
  res.ok = true;
  res.width = width;
  res.norm = normalizeBinDigits(bits);
  return res;
}
}  // namespace top::verify
