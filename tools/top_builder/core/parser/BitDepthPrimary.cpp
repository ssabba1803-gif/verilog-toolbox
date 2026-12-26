#include "parser/BitDepthExpr.h"
#include "parser/BitDepthParser.h"
#include "parser/VerilogKeywords.h"
#include <climits>

namespace top {
namespace bdexpr {
namespace {

// Verilog $clog2: 1보다 작거나 같으면 0, 그 외엔 v 이상이 되는 2의 최소 지수.
long long clog2Value(long long v) {
  if (v <= 1) { return 0; }
  long long p = 1;
  long long r = 0;
  while (p < v) {
    if (p > LLONG_MAX / 2) { return r + 1; }
    p <<= 1;
    ++r;
  }
  return r;
}

}  // namespace

Value Parser::parseGroup() {
  if (depth_ >= kMaxDepth) { return failValue(); }
  ++depth_;
  Value v = parseAdd();
  --depth_;
  if (!v.ok || !takeOp(QLatin1Char(')'))) { return failValue(); }
  return v;
}

Value Parser::parsePrimary() {
  if (pos_ >= t_.size()) { return failValue(); }
  const Tok& k = t_.at(pos_);
  if (k.number) { ++pos_; return numberValue(k); }
  if (k.ident) { return parseIdent(k); }
  if (!takeOp(QLatin1Char('('))) { return failValue(); }
  return parseGroup();
}

Value Parser::parseIdent(const Tok& k) {
  ++pos_;
  const bool system = k.text.startsWith(QLatin1Char('$'));
  if (!system && isVerilogKeyword(k.text)) { return failValue(); }
  if (!system) { return nonConstValue(); }
  if (k.text != QLatin1String("$clog2")) { return failValue(); }
  if (!takeOp(QLatin1Char('('))) { return failValue(); }
  const Value arg = parseGroup();
  if (!arg.ok) { return failValue(); }
  if (!arg.constant) { return nonConstValue(); }
  Value res;
  res.v = clog2Value(arg.v);
  return res;
}

}  // namespace bdexpr

bool bitDepthExprOk(const QString& expr) {
  const QString s = expr.trimmed();
  if (s.isEmpty()) { return false; }
  QVector<bdexpr::Tok> toks;
  if (!bdexpr::tokenize(s, toks) || toks.isEmpty()) { return false; }
  bdexpr::Parser p(toks);
  bdexpr::Value v;
  if (!p.run(v)) { return false; }
  return !v.constant || v.v >= 1;
}

}  // namespace top
