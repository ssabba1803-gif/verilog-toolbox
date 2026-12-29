#pragma once
#include <QStringList>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {
namespace tbdt {

struct SubRow {
  int subIdx = 0;
  int rowIdx = 0;
};

// 이 주소에서 선택되어야 하는 SubTop 비트 마스크(고유 범위 기준).
QString maskAt(const DemuxResult& res, quint16 addr);

// 각 SubTop의 고유 슬레이브(서브 인덱스, 행 인덱스) 목록.
QVector<SubRow> uniqueSlaves(const DemuxResult& res);

void appendDecls(QStringList& out, const DemuxResult& res);
void appendTasks(QStringList& out, const DemuxResult& res);
void appendInit(QStringList& out, const DemuxResult& res);

}  // namespace tbdt
}  // namespace apb_demux
