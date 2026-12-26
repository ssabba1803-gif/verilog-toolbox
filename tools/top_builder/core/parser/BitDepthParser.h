#pragma once
#include "parser/BitDepthInternal.h"

namespace top {
namespace bdexpr {

inline constexpr int kMaxDepth = 48;

// Bit Depth 폭 식의 재귀 하강 파서. 괄호 깊이·단항 부호 개수 상한으로
// 비정상 입력을 자른다.
class Parser {
 public:
  explicit Parser(const QVector<Tok>& t) : t_(t) {}
  bool run(Value& out) {
    out = parseAdd();
    return out.ok && pos_ == t_.size();
  }

 private:
  bool opAt(QChar c) const;
  bool takeOp(QChar c);
  Value numberValue(const Tok& k);
  Value parseAdd();
  Value parseMul();
  Value parseUnary();
  Value parsePrimary();
  Value parseIdent(const Tok& k);
  Value parseGroup();
  const QVector<Tok>& t_;
  int pos_ = 0;
  int depth_ = 0;
};

}  // namespace bdexpr
}  // namespace top
