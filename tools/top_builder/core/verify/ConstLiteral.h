#pragma once
#include <QString>

namespace top::verify {

// Excel 상수 리터럴(예: 4'hF, 13'd0, 1'b0)을 비교용 이진 문자열로 바꾼다.
// norm은 MSB→LSB, 소문자, 앞쪽 0을 제거한 값("0"은 "0").
struct ParsedConst {
  bool ok = false;
  int width = 0;      // 폭 접두사가 없으면 0
  QString norm;
};

ParsedConst parseVerilogConst(const QString& text);

// 이진 자리 문자열을 비교용으로 정규화한다(앞쪽 0 제거, 소문자).
QString normalizeBinDigits(const QString& digits);

}  // namespace top::verify
