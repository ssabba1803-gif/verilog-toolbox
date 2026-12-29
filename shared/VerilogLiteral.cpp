#include "VerilogLiteral.h"
#include <QChar>
namespace toolbox {
namespace {
bool isDigitChar(QChar c) { return c >= '0' && c <= '9'; }
bool isLetter(QChar c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
// 0으로 시작하지 않는 10진 크기(밑줄 허용). 예: 1, 16, 1_6
bool validWidthNumber(const QString& s) {
  if (s.isEmpty() || !isDigitChar(s.at(0)) || s.at(0) == '0') { return false; }
  for (int i = 1; i < s.size(); ++i) {
    const QChar c = s.at(i);
    if (!isDigitChar(c) && c != '_') { return false; }
  }
  return true;
}
// 파라미터 폭 이름. 예: WIDTH, W
bool isIdentWidth(const QString& s) {
  if (s.isEmpty() || (!isLetter(s.at(0)) && s.at(0) != '_')) { return false; }
  for (int i = 1; i < s.size(); ++i) {
    const QChar c = s.at(i);
    if (!isLetter(c) && !isDigitChar(c) && c != '_' && c != '$') {
      return false;
    }
  }
  return true;
}
bool digitAllowed(QChar base, QChar c) {
  const QChar l = c.toLower();
  if (l == '_') { return true; }
  if (l == 'x' || l == 'z' || l == '?') { return base != 'd'; }
  if (base == 'b') { return l == '0' || l == '1'; }
  if (base == 'o') { return l >= '0' && l <= '7'; }
  if (base == 'd') { return isDigitChar(l); }
  return isDigitChar(l) || (l >= 'a' && l <= 'f');
}
// 크기 접두사(숫자 또는 파라미터 이름)를 해석한다. 틀리면 false.
bool applyWidth(const QString& widthText, LiteralShape& out) {
  out.sized = true; out.widthExpr = widthText;
  if (isIdentWidth(widthText)) { return true; }
  if (!validWidthNumber(widthText)) { return false; }
  QString num = widthText;
  num.remove(QLatin1Char('_'));
  bool ok = false;
  const int w = num.toInt(&ok);
  if (!ok || w < 1 || w > kMaxVerilogLiteralWidth) { return false; }
  out.widthKnown = true; out.width = w;
  return true;
}
QString bitGroup(QChar c, int bits, bool& ok) {
  ok = true; const QChar low = c.toLower();
  if (low == 'x' || low == 'z' || low == '?') {
    return QString(bits, low == '?' ? QChar('x') : low);
  }
  int v = -1;
  if (low >= '0' && low <= '9') { v = low.unicode() - '0'; }
  if (low >= 'a' && low <= 'f') { v = low.unicode() - 'a' + 10; }
  if (v < 0 || v >= (1 << bits)) { ok = false; return QString(); }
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
  QString out;
  for (qulonglong x = v; x > 0; x >>= 1) {
    out.prepend((x & 1ULL) ? QLatin1Char('1') : QLatin1Char('0'));
  }
  return out;
}
// 자릿수를 밑에 맞춰 이진 자리로 바꾼다. ok=false면 변환 불가.
QString digitsToBits(const LiteralShape& sh, bool& ok) {
  if (sh.base == 'b') { ok = true; return sh.digits; }
  if (sh.base == 'd') { return decimalBits(sh.digits, ok); }
  ok = true;
  const int group = (sh.base == 'o') ? 3 : 4;
  QString out;
  for (const QChar c : sh.digits) {
    bool gok = true;
    out += bitGroup(c, group, gok);
    if (!gok) { ok = false; return QString(); }
  }
  return out;
}
}  // namespace
LiteralShape parseVerilogLiteral(const QString& text) {
  LiteralShape out;
  const QString s = text.trimmed();
  const int tick = s.indexOf(QLatin1Char('\''));
  if (tick < 0 || tick + 1 >= s.size()) { return out; }
  const QString widthText = s.left(tick);
  int at = tick + 1;
  const bool signedSpec =
      s.at(at) == QLatin1Char('s') || s.at(at) == QLatin1Char('S');
  if (signedSpec) { out.isSigned = true; ++at; }
  if (at >= s.size()) { return out; }
  const QChar base = s.at(at).toLower();
  const bool baseOk = base == QLatin1Char('b') || base == QLatin1Char('o') ||
                      base == QLatin1Char('d') || base == QLatin1Char('h');
  if (!baseOk) { return out; }
  const QString raw = s.mid(at + 1);
  if (raw.isEmpty() || raw.at(0) == QLatin1Char('_')) { return out; }
  for (const QChar c : raw) {
    if (!digitAllowed(base, c)) { return out; }
  }
  if (!widthText.isEmpty() && !applyWidth(widthText, out)) { return out; }
  out.base = base.toLatin1();
  QString d = raw.toLower();
  d.remove(QLatin1Char('_'));
  out.digits = d;
  out.hasXZ = d.contains(QLatin1Char('x')) ||
              d.contains(QLatin1Char('z')) || d.contains(QLatin1Char('?'));
  out.ok = true;
  return out;
}
bool isVerilogLiteral(const QString& text) {
  if (text != text.trimmed()) { return false; }
  const LiteralShape sh = parseVerilogLiteral(text);
  return sh.ok && (!sh.sized || sh.widthKnown);
}
QString normalizeBinDigits(const QString& digits) {
  QString out = digits.trimmed().toLower();
  int i = 0;
  while (i + 1 < out.size() && out.at(i) == QLatin1Char('0')) { ++i; }
  out = out.mid(i);
  return out.isEmpty() ? QStringLiteral("0") : out;
}
LiteralBits verilogLiteralBits(const QString& text) {
  LiteralBits res;
  const LiteralShape sh = parseVerilogLiteral(text);
  if (!sh.ok || (sh.sized && !sh.widthKnown)) { return res; }
  const int maxW = kMaxVerilogLiteralWidth;
  if (sh.width > maxW || sh.digits.size() > maxW) { return res; }
  bool ok = false;
  QString bits = digitsToBits(sh, ok);
  if (!ok || bits.size() > maxW) { return res; }
  if (sh.width > bits.size()) {
    bits = QString(sh.width - bits.size(), QLatin1Char('0')) + bits;
  }
  res.ok = true; res.sized = sh.sized; res.width = sh.width;
  res.hasXZ = sh.hasXZ; res.bits = bits;
  res.norm = normalizeBinDigits(bits);
  return res;
}
}  // namespace toolbox
