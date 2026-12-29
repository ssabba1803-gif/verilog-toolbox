#pragma once
#include <QHash>
#include <QString>
#include <QVector>
#include "generator/GenConcat.h"
#include "types/NetInfo.h"

namespace top {
namespace gen {

// 포트 선언부를 컬럼 정렬 + 방향 주석과 함께 만든다. 조건 없는 포트가
// 없으면 false를 돌려주고 error를 채운다.
bool emitPortsText(const QVector<NetInfo>& nets,
                   const QHash<QString, QString>& comments,
                   QString& portText, QString& error);

// 내부 wire 선언부를 컬럼 정렬 + 방향 주석과 함께 만든다.
// wire가 하나도 없으면 false.
bool emitWiresText(const QVector<NetInfo>& nets, const ConcatOutput& cat,
                   const QHash<QString, QString>& comments,
                   QString& wireText);

}  // namespace gen
}  // namespace top
