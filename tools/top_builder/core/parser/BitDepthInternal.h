#pragma once
#include <QChar>
#include <QString>
#include <QVector>

namespace top {
namespace bdexpr {

struct Tok {
  QChar c;
  QString text;
  bool ident = false;
  bool number = false;
};

// 식별자·숫자·연산자(+ - * / ( ))만 토큰으로 만든다. 공백은 토큰 사이에만
// 허용된다. 그 밖의 문자나 빈 입력은 false.
bool tokenize(const QString& s, QVector<Tok>& out);

struct Value {
  bool ok = true;
  bool constant = true;
  long long v = 0;
};

Value failValue();
Value nonConstValue();
Value addValues(const Value& a, const Value& b, bool subtract);
Value mulValues(const Value& a, const Value& b);
Value divValues(const Value& a, const Value& b);

}  // namespace bdexpr
}  // namespace top
