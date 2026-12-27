#include "parser/WidthEvalInternal.h"
#include <QMap>

namespace bypass {
namespace wdetail {
namespace {

qlonglong clog2Value(qlonglong n) {
  qlonglong k = 0;
  qlonglong p = 1;
  while (p < n && k < 62) { p <<= 1; ++k; }
  return k;
}

}  // namespace

bool Parser::opAt(QChar c) const {
  return pos_ < t_.size() && !t_.at(pos_).ident && !t_.at(pos_).number &&
         t_.at(pos_).op == c;
}

bool Parser::takeOp(QChar c) {
  if (!opAt(c)) { return false; }
  ++pos_;
  return true;
}

WidthValue Parser::clog2Call() {
  const WidthValue arg = parseAdd();
  if (!arg.syntaxOk || !takeOp(QLatin1Char(')'))) { return WidthValue(); }
  if (!arg.constant) { return symbolic(); }
  return valueOf(clog2Value(arg.value));
}

WidthValue Parser::parsePrimary() {
  if (pos_ >= t_.size()) { return WidthValue(); }
  const Tok& k = t_.at(pos_);
  if (k.number) { return parseNumber(); }
  if (k.ident) { return parseIdent(); }
  return parseParen();
}

WidthValue Parser::parseNumber() {
  ++pos_;
  bool ok = false;
  const qlonglong v = t_.at(pos_ - 1).text.toLongLong(&ok);
  if (!ok) { return WidthValue(); }
  return valueOf(v);
}

WidthValue Parser::parseIdent() {
  const QString name = t_.at(pos_).text;
  ++pos_;
  if (name == QLatin1String("$clog2")) {
    return takeOp(QLatin1Char('(')) ? clog2Call() : WidthValue();
  }
  const auto it = vars_.constFind(name);
  if (it != vars_.constEnd()) { return valueOf(it.value()); }
  return symbolic();
}

WidthValue Parser::parseParen() {
  if (!takeOp(QLatin1Char('('))) { return WidthValue(); }
  const WidthValue inner = parseAdd();
  if (!inner.syntaxOk || !takeOp(QLatin1Char(')'))) { return WidthValue(); }
  return inner;
}

}  // namespace wdetail
}  // namespace bypass
