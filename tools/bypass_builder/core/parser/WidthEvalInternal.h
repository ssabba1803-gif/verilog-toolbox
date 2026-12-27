#pragma once
#include <QString>
#include <QVector>
#include "parser/WidthEval.h"

namespace bypass {
namespace wdetail {

struct Tok {
  QString text;
  QChar op;
  bool number = false;
  bool ident = false;
};

bool tokenize(const QString& s, QVector<Tok>& out);

constexpr qlonglong kWidthLimit = 1LL << 40;

inline WidthValue valueOf(qlonglong v) {
  WidthValue r;
  r.syntaxOk = true;
  r.constant = true;
  r.value = v;
  return r;
}

inline WidthValue symbolic() {
  WidthValue r;
  r.syntaxOk = true;
  return r;
}

class Parser {
 public:
  Parser(const QVector<Tok>& toks, const QMap<QString, qlonglong>& vars);
  WidthValue parse();

 private:
  WidthValue parseAdd();
  WidthValue parseMul();
  WidthValue parseUnary();
  WidthValue parsePrimary();
  WidthValue parseNumber();
  WidthValue parseIdent();
  WidthValue parseParen();
  WidthValue clog2Call();
  bool opAt(QChar c) const;
  bool takeOp(QChar c);
  const QVector<Tok>& t_;
  const QMap<QString, qlonglong>& vars_;
  int pos_ = 0;
};

}  // namespace wdetail
}  // namespace bypass
