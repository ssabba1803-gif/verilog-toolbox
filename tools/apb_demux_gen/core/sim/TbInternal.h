#pragma once
#include <QStringList>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {
namespace tbd {

QString maskLiteral(int n, int slaveIndex);
QString addrLiteral(quint16 addr);
QString reg32(quint32 value);

void appendDecls(QStringList& out, const ModuleUnit& unit,
                 const QVector<Row>& rows);
void appendTasks(QStringList& out, const QVector<Row>& rows);
void appendInit(QStringList& out, const QVector<Row>& rows,
                const QVector<quint16>& unmapped);

}  // namespace tbd
}  // namespace apb_demux
