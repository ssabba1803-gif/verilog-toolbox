#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"

namespace top::verify {

// 서브모듈 하나의 L1 검증용 블랙박스 스텁(포트 선언만, Verilog-2001).
// 연접(concat) 포트도 Excel 행의 Bit Depth 그대로 선언한다.
QString verifyStubText(const ModuleSource& module, const QStringList& params);

// 모듈명 → 스텁 텍스트. 같은 모듈명은 한 번만 만든다.
QMap<QString, QString> buildVerifyStubs(const QVector<ModuleSource>& modules,
                                        const QStringList& params);

}  // namespace top::verify
