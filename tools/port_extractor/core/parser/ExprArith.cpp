#include "ExprArith.h"
#include <climits>

namespace vpe {
namespace {
ExprResult overflow() {
  return exprFail(ExprState::Invalid, "폭 식 계산 오버플로");
}

bool addOverflows(long long a, long long b) {
  if (b > 0) { return a > LLONG_MAX - b; }
  if (b < 0) { return a < LLONG_MIN - b; }
  return false;
}

bool subOverflows(long long a, long long b) {
  if (b < 0) { return a > LLONG_MAX + b; }
  if (b > 0) { return a < LLONG_MIN + b; }
  return false;
}

bool mulOverflows(long long a, long long b) {
  if (a == 0 || b == 0) { return false; }
  if (a > 0 && b > 0) { return a > LLONG_MAX / b; }
  if (a > 0 && b < 0) { return b < LLONG_MIN / a; }
  if (a < 0 && b > 0) { return a < LLONG_MIN / b; }
  return a < LLONG_MAX / b;
}
}  // namespace

ExprResult arithAdd(long long a, long long b) {
  if (addOverflows(a, b)) { return overflow(); }
  return exprOk(a + b);
}

ExprResult arithSub(long long a, long long b) {
  if (subOverflows(a, b)) { return overflow(); }
  return exprOk(a - b);
}

ExprResult arithMul(long long a, long long b) {
  if (mulOverflows(a, b)) { return overflow(); }
  return exprOk(a * b);
}

ExprResult arithDiv(long long a, long long b) {
  if (b == 0) { return exprFail(ExprState::Invalid, "0으로 나눔"); }
  if (a == LLONG_MIN && b == -1) { return overflow(); }
  return exprOk(a / b);
}

ExprResult arithMod(long long a, long long b) {
  if (b == 0) { return exprFail(ExprState::Invalid, "0으로 나눔"); }
  if (a == LLONG_MIN && b == -1) { return exprOk(0); }
  return exprOk(a % b);
}

ExprResult arithNeg(long long a) {
  if (a == LLONG_MIN) { return overflow(); }
  return exprOk(-a);
}

// Verilog 시프트(<<, >>, <<<, >>>). 폭 계산용이라 값은 부호 있는 64비트에
// 들어오는 것만 정상으로 본다.
ExprResult arithShl(long long a, long long b) {
  if (b < 0) { return exprFail(ExprState::Invalid, "음수 시프트"); }
  if (a == 0) { return exprOk(0); }
  if (b >= 63) { return exprFail(ExprState::Invalid, "시프트 오버플로"); }
  const unsigned long long ua = static_cast<unsigned long long>(a);
  const unsigned long long r = ua << b;
  if (r > static_cast<unsigned long long>(LLONG_MAX)) {
    return exprFail(ExprState::Invalid, "시프트 오버플로");
  }
  return exprOk(static_cast<long long>(r));
}

ExprResult arithShr(long long a, long long b, bool arith) {
  if (b < 0) { return exprFail(ExprState::Invalid, "음수 시프트"); }
  if (b >= 64 && arith && a < 0) { return exprOk(-1); }
  if (b >= 64) { return exprOk(0); }
  if (arith) { return exprOk(a >> b); }
  const unsigned long long u = static_cast<unsigned long long>(a) >> b;
  if (u > static_cast<unsigned long long>(LLONG_MAX)) {
    return exprFail(ExprState::Invalid, "시프트 오버플로");
  }
  return exprOk(static_cast<long long>(u));
}

// 정수 거듭제곱. 음수 지수는 IEEE에서도 0/x로 갈려 폭 계산에는 쓰지 않는다.
ExprResult arithPow(long long a, long long b) {
  if (b < 0) {
    return exprFail(ExprState::Unsupported, "음수 지수 거듭제곱");
  }
  long long r = 1;
  long long base = a;
  long long e = b;
  while (e > 0) {
    ExprResult m = arithMul(r, (e & 1) ? base : 1);
    if (m.state != ExprState::Ok) { return m; }
    r = m.value;
    e >>= 1;
    ExprResult q = arithMul(base, base);
    if (q.state != ExprState::Ok) { return e > 0 ? q : exprOk(r); }
    base = q.value;
  }
  return exprOk(r);
}
}  // namespace vpe
