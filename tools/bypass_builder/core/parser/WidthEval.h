#pragma once
#include <QMap>
#include <QString>

namespace bypass {

// Bit Depth 폭 식을 파라미터 기본값으로 계산한 결과.
struct WidthValue {
  bool syntaxOk = false;   // 허용된 토큰·식이면 true
  bool constant = false;   // 모든 이름을 값으로 바꿔 계산했으면 true
  qlonglong value = 0;     // constant일 때만 유효
};

// 식: 숫자, 이름, + - * /, 괄호, $clog2(...).
// 허용 토큰이 아니거나 식이 깨졌으면 syntaxOk=false.
WidthValue evalWidthExpr(const QString& expr,
                         const QMap<QString, qlonglong>& vars);

}  // namespace bypass
