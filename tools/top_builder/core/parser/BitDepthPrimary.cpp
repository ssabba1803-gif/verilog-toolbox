#include "parser/BitDepthExpr.h"
#include "parser/BitDepthParser.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace bdexpr {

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
  return nonConstValue();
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
