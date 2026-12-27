#pragma once
#include <QString>
#include <QStringList>

namespace top {

// 10진 숫자 문자열인가(빈 문자열은 false).
bool isAllDigits(const QString& s);

// 10진 숫자만으로 된 작은 정수(0..maxVal)를 읽는다. 넘치면 false.
bool smallIntValue(const QString& digits, int maxVal, int& out);

// Top Net Name이 NC(대소문자 무시)인가.
bool isNcName(const QString& s);

// 1'b0, 8'd0, 4'hF 같은 Verilog 상수 리터럴인가.
bool isConstLiteral(const QString& s);

// 키워드 여부를 보지 않은 단순 식별자 모양인가([A-Za-z_][A-Za-z0-9_$]*).
bool isSimpleName(const QString& s);

// 1 이상 정수 또는 허용 문자만 쓴 폭 식인가(코드 삽입 방지).
bool bitDepthSyntaxOk(const QString& expr);

// 폭 비교: 둘 다 정수면 값으로, 아니면 원문 그대로 비교한다.
bool sameBitDepth(const QString& a, const QString& b);

// 폭 식에서 파라미터 이름만 순서대로 뽑는다($clog2 같은 시스템 함수 제외).
QStringList identifiersIn(const QString& expr);

}  // namespace top
