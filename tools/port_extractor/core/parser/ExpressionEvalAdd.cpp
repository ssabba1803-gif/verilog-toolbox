#include "ExprArith.h"
#include "ExprEvaluator.h"

namespace vpe {
// 시프트(<<, >>, <<<, >>>)는 +,- 보다 우선순위가 낮다(Verilog).
ExprResult ExprEvaluator::parseShift() {
  ExprResult v = parseAdd();
  if (v.state != ExprState::Ok) { return v; }
  while (isOp("<<") || isOp(">>") || isOp("<<<") || isOp(">>>")) {
    const std::string op = peek().text;
    ++pos_;
    ExprResult rhs = parseAdd();
    if (rhs.state != ExprState::Ok) { return rhs; }
    if (op == "<<" || op == "<<<") {
      v = arithShl(v.value, rhs.value);
    } else {
      v = arithShr(v.value, rhs.value, op == ">>>");
    }
    if (v.state != ExprState::Ok) { return v; }
  }
  return v;
}

ExprResult ExprEvaluator::parseAdd() {
  if (depth_ >= kMaxDepth) {
    return exprFail(ExprState::Unsupported, "괄호 중첩이 너무 깊음");
  }
  ++depth_;
  ExprResult v = parseAddBody();
  --depth_;
  return v;
}

ExprResult ExprEvaluator::parseAddBody() {
  ExprResult v = parseMul();
  if (v.state != ExprState::Ok) { return v; }
  while (isOp("+") || isOp("-")) {
    std::string op = peek().text;
    ++pos_;
    ExprResult rhs = parseMul();
    if (rhs.state != ExprState::Ok) { return rhs; }
    ExprResult c = (op == "+") ? arithAdd(v.value, rhs.value)
                               : arithSub(v.value, rhs.value);
    if (c.state != ExprState::Ok) { return c; }
    v = c;
  }
  return v;
}
}  // namespace vpe
