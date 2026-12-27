#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"

namespace top {
namespace gen {

// 폭 식을 Verilog 범위로 바꾼다. 정수 1(스칼라)은 빈 문자열.
// 계산 안 된 파라미터 식은 원문을 그대로 두고 -1:0만 붙인다.
QString widthRange(const QString& bitDepth);

QString portDecl(const QString& topType, const QString& bitDepth,
                 const QString& name);

QString wireDecl(const QString& bitDepth, const QString& name);

// bypass 토글이 켜진 모듈은 <모듈명>_bypass를 인스턴스 타입으로 쓴다.
QString effectiveModuleName(const ModuleSource& module);

QString headerComment(const QString& topName,
                      const QVector<ModuleSource>& modules,
                      const QStringList& params);

QString instanceBlock(const ModuleSource& module);

}  // namespace gen
}  // namespace top
