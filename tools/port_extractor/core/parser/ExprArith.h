#pragma once
#include "ExprResult.h"

namespace vpe {
ExprResult arithAdd(long long a, long long b);
ExprResult arithSub(long long a, long long b);
ExprResult arithMul(long long a, long long b);
ExprResult arithDiv(long long a, long long b);
ExprResult arithMod(long long a, long long b);
ExprResult arithPow(long long a, long long b);
ExprResult arithNeg(long long a);
ExprResult arithShl(long long a, long long b);
ExprResult arithShr(long long a, long long b, bool arith);
}  // namespace vpe
