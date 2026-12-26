#include "parser/BitDepthParser.h"
#include <climits>

namespace top {
namespace bdexpr {

bool Parser::opAt(QChar c) const {
  return pos_ < t_.size() && !t_.at(pos_).ident && !t_.at(pos_).number &&
         t_.at(pos_).c == c;
}

bool Parser::takeOp(QChar c) {
  if (!opAt(c)) { return false; }
  ++pos_;
  return true;
}

Value Parser::numberValue(const Tok& k) {
  bool ok = false;
  const long long v = k.text.toLongLong(&ok);
  if (!ok) { return failValue(); }
  Value r;
  r.v = v;
  return r;
}

Value Parser::parseAdd() {
  Value v = parseMul();
  while (v.ok && (opAt(QLatin1Char('+')) || opAt(QLatin1Char('-')))) {
    const bool minus = opAt(QLatin1Char('-'));
    ++pos_;
    const Value rhs = parseMul();
    if (!rhs.ok) { return failValue(); }
    v = addValues(v, rhs, minus);
  }
  return v;
}

Value Parser::parseMul() {
  Value v = parseUnary();
  while (v.ok && (opAt(QLatin1Char('*')) || opAt(QLatin1Char('/')))) {
    const bool divide = opAt(QLatin1Char('/'));
    ++pos_;
    const Value rhs = parseUnary();
    if (!rhs.ok) { return failValue(); }
    v = divide ? divValues(v, rhs) : mulValues(v, rhs);
  }
  return v;
}

Value Parser::parseUnary() {
  bool neg = false;
  int signs = 0;
  while (opAt(QLatin1Char('-')) || opAt(QLatin1Char('+'))) {
    if (opAt(QLatin1Char('-'))) { neg = !neg; }
    ++pos_;
    if (++signs > kMaxDepth) { return failValue(); }
  }
  Value v = parsePrimary();
  if (!v.ok || !v.constant || !neg) { return v; }
  if (v.v == LLONG_MIN) { return failValue(); }
  v.v = -v.v;
  return v;
}

}  // namespace bdexpr
}  // namespace top
