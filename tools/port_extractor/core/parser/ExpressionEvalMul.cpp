#include "ExprArith.h"
#include "ExprEvaluator.h"

namespace vpe {
ExprResult ExprEvaluator::parseMul() {
  ExprResult v = parsePow();
  if (v.state != ExprState::Ok) { return v; }
  while (isOp("*") || isOp("/") || isOp("%")) {
    std::string op = peek().text;
    ++pos_;
    ExprResult rhs = parsePow();
    if (rhs.state != ExprState::Ok) { return rhs; }
    ExprResult c;
    if (op == "*") { c = arithMul(v.value, rhs.value); }
    else if (op == "/") { c = arithDiv(v.value, rhs.value); }
    else { c = arithMod(v.value, rhs.value); }
    if (c.state != ExprState::Ok) { return c; }
    v = c;
  }
  return v;
}

// Verilog-2005 거듭제곱(**): 단항보다 낮고 * / % 보다 높으며 왼쪽 결합이다.
ExprResult ExprEvaluator::parsePow() {
  ExprResult v = parseUnary();
  while (isOp("**")) {
    ++pos_;
    ExprResult rhs = parseUnary();
    if (rhs.state != ExprState::Ok) { return rhs; }
    if (v.state != ExprState::Ok) { continue; }
    v = arithPow(v.value, rhs.value);
    if (v.state != ExprState::Ok) { return v; }
  }
  return v;
}
}  // namespace vpe
