#pragma once
#include <QString>
#include <QVector>
#include "types/StubTypes.h"

namespace stub {

QString detectClock(const QVector<Port>& ports);
QString detectReset(const QVector<Port>& ports, bool* activeLow);
bool resetLooksActiveLow(const QString& name);
bool isApbDesign(const QVector<Port>& ports);
bool isApbPreadyName(const QString& name);
bool isApbPrdataName(const QString& name);
bool isApbPslverrName(const QString& name);
// output 이름과 짝이 맞는 input 포트(예: data_o -> data_i)를 찾는다.
QString videoPartner(const QString& outName, const QVector<Port>& ports);
void classifyDefaults(StubDesign& design);
// 이름 점수(내부 분류용): -1이면 클럭/리셋 아님.
int clockScoreOf(const QString& name);
int resetScoreOf(const QString& name);

}  // namespace stub
