#pragma once
#include <QString>

// Verilog 정수 리터럴 해석을 한 곳에 모은다.
// Port Extractor(연접 분해)와 Top Builder(검증·생성)가 같은 규칙을 쓴다.
namespace toolbox {

// 리터럴 폭·자릿수 상한(비트). 100000000'b0 같은 입력의 대형 할당을 막는다.
inline constexpr int kMaxVerilogLiteralWidth = 1 << 20;

// 리터럴 모양 해석 결과. 크기 접두사는 10진 숫자 또는 파라미터 이름까지 읽는다.
struct LiteralShape {
  bool ok = false;
  bool sized = false;       // 크기 접두사가 있음
  bool widthKnown = false;  // 크기가 10진 숫자로 확정됨
  int width = 0;            // widthKnown일 때 비트 폭(1 이상)
  QString widthExpr;        // 크기 접두사 원문(숫자 또는 파라미터 이름)
  bool isSigned = false;    // 's 표기
  char base = 'd';          // b | o | d | h (소문자)
  QString digits;           // 밑줄을 뺀 자릿수(소문자, x/z/? 유지)
  bool hasXZ = false;       // x/z/? 자릿수 포함
};

// 리터럴을 MSB→LSB 이진 문자열까지 바꾼 결과.
struct LiteralBits {
  bool ok = false;
  bool sized = false;
  int width = 0;   // 숫자 크기(확정)일 때 비트 폭, 크기 없으면 0
  bool hasXZ = false;
  QString bits;    // 폭만큼 채운 이진 자릿수(소문자, x/z 포함)
  QString norm;    // 앞쪽 0을 제거한 비교용 값("0"은 "0")
};

// 앞뒤 공백을 다듬어 리터럴 모양을 해석한다.
LiteralShape parseVerilogLiteral(const QString& text);

// 기존 '상수 리터럴' 판정 계약: 앞뒤 공백이 없고, 크기가 있으면 10진 숫자
// (0으로 시작하지 않음)이며 밑별 자릿수만 쓴다. SystemVerilog의 크기 없는
// '0/'1 표기와 파라미터 폭은 이 판정에서는 거짓이다.
bool isVerilogLiteral(const QString& text);

// 리터럴을 이진 문자열로 바꾼다. 파라미터 폭처럼 값이 미확정이면 ok=false.
LiteralBits verilogLiteralBits(const QString& text);

// 이진 자리 문자열을 비교용으로 정규화한다(앞쪽 0 제거, 소문자).
QString normalizeBinDigits(const QString& digits);

}  // namespace toolbox
