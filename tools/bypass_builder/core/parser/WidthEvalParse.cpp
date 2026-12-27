#include "parser/WidthEvalInternal.h"

namespace bypass {
namespace wdetail {

Parser::Parser(const QVector<Tok>& toks,
               const QMap<QString, qlonglong>& vars)
    : t_(toks), vars_(vars) {}

WidthValue Parser::parse() {
  const WidthValue v = parseAdd();
  if (!v.syntaxOk || pos_ != t_.size()) { return WidthValue(); }
  return v;
}

WidthValue Parser::parseAdd() {
  WidthValue v = parseMul();
  while (v.syntaxOk && (opAt(QLatin1Char('+')) || opAt(QLatin1Char('-')))) {
    const bool minus = opAt(QLatin1Char('-'));
    ++pos_;
    const WidthValue rhs = parseMul();
    if (!rhs.syntaxOk) { return WidthValue(); }
    if (!v.constant || !rhs.constant) { v = symbolic(); continue; }
    const qlonglong r = minus ? v.value - rhs.value : v.value + rhs.value;
    if (r > kWidthLimit || r < -kWidthLimit) { return WidthValue(); }
    v.value = r;
  }
  return v;
}

WidthValue Parser::parseMul() {
  WidthValue v = parseUnary();
  while (v.syntaxOk && (opAt(QLatin1Char('*')) || opAt(QLatin1Char('/')))) {
    const bool divide = opAt(QLatin1Char('/'));
    ++pos_;
    const WidthValue rhs = parseUnary();
    if (!rhs.syntaxOk) { return WidthValue(); }
    if (!v.constant || !rhs.constant) { v = symbolic(); continue; }
    if (divide && rhs.value == 0) { return WidthValue(); }
    const qlonglong r = divide ? v.value / rhs.value : v.value * rhs.value;
    if (r > kWidthLimit || r < -kWidthLimit) { return WidthValue(); }
    v.value = r;
  }
  return v;
}

WidthValue Parser::parseUnary() {
  bool neg = false;
  int signs = 0;
  while (opAt(QLatin1Char('-')) || opAt(QLatin1Char('+'))) {
    if (opAt(QLatin1Char('-'))) { neg = !neg; }
    ++pos_;
    if (++signs > 8) { return WidthValue(); }
  }
  WidthValue v = parsePrimary();
  if (v.syntaxOk && v.constant && neg) { v.value = -v.value; }
  return v;
}

}  // namespace wdetail
}  // namespace bypass
