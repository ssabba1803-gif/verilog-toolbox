#pragma once
#include <QHash>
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

QString headerComment(const QString& topName,
                      const QVector<ModuleSource>& modules,
                      const QStringList& params);

QString instanceBlock(const ModuleSource& module,
                      const QHash<QString, QString>& catWires,
                      const QHash<QString, QString>& netComments,
                      QString& error);

}  // namespace gen
}  // namespace top
