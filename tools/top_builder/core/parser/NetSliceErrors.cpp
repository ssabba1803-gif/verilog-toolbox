#include "parser/NetSliceInternal.h"
#include "parser/TokenRules.h"

namespace top {

QString expandIndexPlaceholder(const QString& base, int index) {
  return QString(base).replace(QStringLiteral("{i}"), QString::number(index));
}

QString sliceSuffixText(bool sliced, int hi, int lo) {
  if (!sliced) { return QString(); }
  if (hi == lo) { return QString("[%1]").arg(hi); }
  return QString("[%1:%2]").arg(hi).arg(lo);
}

QString bitRangeText(int hi, int lo) {
  return sliceSuffixText(true, hi, lo);
}

namespace slicedetail {

NetTemplate fail(NetTemplate t, const QString& error,
                 const QString& action) {
  t.ok = false;
  t.error = error;
  t.action = action;
  return t;
}

NetTemplate badName(NetTemplate t, const QString& text) {
  return fail(t,
      QString("Top Net Name '%1'이(가) 올바른 Verilog 식별자가 아닙니다.")
          .arg(text),
      "영문/숫자/_/$만 쓰고 숫자로 시작하지 않게 적으세요. "
      "상수 고정은 1'b0 같은 리터럴로 적으세요.");
}

NetTemplate badSlice(NetTemplate t, const QString& text) {
  return fail(t,
      QString("Top Net Name '%1'의 비트 슬라이스 형식이 올바르지 않습니다.")
          .arg(text),
      "bus[7:0] · bus[15:8] · flags[0]처럼 대괄호 안에 상수 정수만 "
      "적으세요(음수·소수·변수 불가).");
}

NetTemplate parseIndex(NetTemplate t, const QString& text,
                       const QString& digits, int& out) {
  if (!isAllDigits(digits)) { return badSlice(t, text); }
  if (!smallIntValue(digits, kMaxNetBitIndex, out)) {
    return fail(t,
        QString("Top Net Name '%1'의 비트 번호가 너무 큽니다(최대 %2).")
            .arg(text).arg(kMaxNetBitIndex),
        QString("%1 이하의 상수 정수로 적으세요.").arg(kMaxNetBitIndex));
  }
  return t;
}

}  // namespace slicedetail
}  // namespace top
