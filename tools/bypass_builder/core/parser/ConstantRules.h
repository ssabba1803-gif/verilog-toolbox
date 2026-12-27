#pragma once
#include <QString>

namespace bypass {

// Bypass 칸의 상수 값(0, 1, 0xFF, 8'hA5, 4'b1010 등)을 해석한 결과.
struct ConstValue {
  bool ok = false;
  bool hasSize = false;        // 리터럴이 비트 폭을 선언했는가
  bool cStyle = false;         // 0x/0b C 스타일(Verilog 리터럴이 아님)
  int size = 0;
  unsigned long long value = 0;
  QString cause;               // 실패 시 원인
  QString action;              // 실패 시 해결
};

// 10진 정수, 0x/0b C 스타일, Verilog 크기 리터럴(8'hA5)을 해석한다.
ConstValue parseConstant(const QString& text);

// 출력 포트 폭(width>0)에 맞는 Verilog-2001 리터럴로 맞춘다.
// width<=0이면 원문을 Verilog-2001 형식으로만 정리한다.
QString formatConstant(const ConstValue& c, int width,
                       const QString& original);

}  // namespace bypass
