#pragma once
#include <QHash>
#include <QString>
#include "types/StubTypes.h"

namespace stub {

// 정수 상수식(숫자·파라미터 이름·+ - * / 괄호)을 계산한다.
bool evalConst(const QString& expr, const QHash<QString, int>& params,
               int& out);
// "[7:0]" 같은 범위에서 비트폭과 복제식을 채운다.
void resolveRange(const QString& range, const QHash<QString, int>& params,
                  Port& p);
QString zeroLiteral(const Port& p);
QString oneLiteral(const Port& p);

}  // namespace stub
