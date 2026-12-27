#pragma once
#include <QString>
#include <QVector>
#include "types/MemTypes.h"

namespace mem {
namespace vgen {

QString rangeOf(int width);
QString headerBlock(const Config& cfg);
QString declBlock(const QVector<MemPort>& ports);
QString fpgaBlock(const Config& cfg, const QVector<MemPort>& ports);
QString behavBlock(const Config& cfg, const QVector<MemPort>& ports);
QString sram1pModel(const Config& cfg, const QVector<MemPort>& ports);
QString sram2pModel(const Config& cfg, const QVector<MemPort>& ports);
QString romModel(const Config& cfg, const QVector<MemPort>& ports);
QString ctrlModel(const Config& cfg, const QVector<MemPort>& ports);

// Role에 매핑된 포트의 Signal Name. 없으면 빈 문자열.
QString sigOf(const QVector<MemPort>& ports, const QString& role);

// 폭에 맞는 "reg [W-1:0]" 선언 문자열.
QString regDecl(const QString& name, int width);

}  // namespace vgen
}  // namespace mem
