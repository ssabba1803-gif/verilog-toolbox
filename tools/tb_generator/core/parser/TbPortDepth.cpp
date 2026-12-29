#include "parser/TbPortDepth.h"
#include <QChar>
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

bool isIdentStart(QChar c) {
  return (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
         (c >= QLatin1Char('a') && c <= QLatin1Char('z')) ||
         c == QLatin1Char('_');
}
bool isIdentChar(QChar c) {
  return isIdentStart(c) ||
         (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
         c == QLatin1Char('$');
}

// 폭 식 문법: 항(term)을 +,-로, 인자(factor)를 *,/로 이은 식.
// 인자는 괄호 식, 식별자, 10진 숫자만 허용한다.
class ExprParser {
 public:
  explicit ExprParser(const QString& s) : s_(s) {}
  bool parse() {
    if (!expr()) { return false; }
    skipWs();
    return pos_ == s_.size();
  }

 private:
  void skipWs() {
    while (pos_ < s_.size() && s_.at(pos_).isSpace()) { ++pos_; }
  }
  bool expr() {
    if (!term()) { return false; }
    while (true) {
      skipWs();
      const bool op = pos_ < s_.size() &&
          (s_.at(pos_) == QLatin1Char('+') || s_.at(pos_) == QLatin1Char('-'));
      if (!op) { return true; }
      ++pos_;
      if (!term()) { return false; }
    }
  }
  bool term() {
    if (!factor()) { return false; }
    while (true) {
      skipWs();
      const bool op = pos_ < s_.size() &&
          (s_.at(pos_) == QLatin1Char('*') || s_.at(pos_) == QLatin1Char('/'));
      if (!op) { return true; }
      ++pos_;
      if (!factor()) { return false; }
    }
  }
  bool factor() {
    skipWs();
    if (pos_ >= s_.size()) { return false; }
    const QChar c = s_.at(pos_);
    if (c == QLatin1Char('(')) { return paren(); }
    if (isIdentStart(c)) { return ident(); }
    if (c >= QLatin1Char('0') && c <= QLatin1Char('9')) { return number(); }
    return false;
  }
  bool paren() {
    ++pos_;
    if (!expr()) { return false; }
    skipWs();
    if (pos_ >= s_.size() || s_.at(pos_) != QLatin1Char(')')) { return false; }
    ++pos_;
    return true;
  }
  bool ident() {
    ++pos_;
    while (pos_ < s_.size() && isIdentChar(s_.at(pos_))) { ++pos_; }
    return true;
  }
  bool number() {
    const int start = pos_;
    while (pos_ < s_.size() && s_.at(pos_) >= QLatin1Char('0') &&
           s_.at(pos_) <= QLatin1Char('9')) {
      ++pos_;
    }
    return pos_ > start;
  }
  const QString& s_;
  int pos_ = 0;
};

}  // namespace

bool parseBitDepth(const QString& text, int& width, bool& widthKnown,
                   QString& widthExpr) {
  const QString t = text.trimmed();
  widthKnown = true;
  widthExpr.clear();
  if (t.isEmpty()) { return false; }
  if (digitsOnly(t)) { return parseNumber(t, width); }
  if (parseRange(t, width)) { return true; }
  if (!ExprParser(t).parse()) { return false; }
  widthKnown = false;
  widthExpr = t;
  return true;
}

}  // namespace tb
