#include "parser/BitDepthInternal.h"
#include <climits>

namespace top {
namespace bdexpr {
namespace {

bool addOver(long long a, long long b) {
  if (b > 0) { return a > LLONG_MAX - b; }
  if (b < 0) { return a < LLONG_MIN - b; }
  return false;
}

bool subOver(long long a, long long b) {
  if (b < 0) { return a > LLONG_MAX + b; }
  if (b > 0) { return a < LLONG_MIN + b; }
  return false;
}

bool mulOver(long long a, long long b) {
  if (a == 0 || b == 0) { return false; }
  if (a > 0 && b > 0) { return a > LLONG_MAX / b; }
  if (a > 0 && b < 0) { return b < LLONG_MIN / a; }
  if (a < 0 && b > 0) { return a < LLONG_MIN / b; }
  return a < LLONG_MAX / b;
}

Value constValue(long long v) {
  Value r;
  r.v = v;
  return r;
}

}  // namespace

Value failValue() {
  Value r;
  r.ok = false;
  return r;
}

Value nonConstValue() {
  Value r;
  r.constant = false;
  return r;
}

Value addValues(const Value& a, const Value& b, bool subtract) {
  if (!a.constant || !b.constant) { return nonConstValue(); }
  if (!subtract && addOver(a.v, b.v)) { return failValue(); }
  if (subtract && subOver(a.v, b.v)) { return failValue(); }
  return constValue(subtract ? a.v - b.v : a.v + b.v);
}

Value mulValues(const Value& a, const Value& b) {
  if (!a.constant || !b.constant) { return nonConstValue(); }
  if (mulOver(a.v, b.v)) { return failValue(); }
  return constValue(a.v * b.v);
}

Value divValues(const Value& a, const Value& b) {
  if (b.constant && b.v == 0) { return failValue(); }
  if (!a.constant || !b.constant) { return nonConstValue(); }
  if (a.v == LLONG_MIN && b.v == -1) { return failValue(); }
  return constValue(a.v / b.v);
}

}  // namespace bdexpr
}  // namespace top
