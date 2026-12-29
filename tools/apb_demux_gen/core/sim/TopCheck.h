#pragma once
#include <QStringList>
#include "types/DemuxTypes.h"

namespace apb_demux {

// apb_demux_top.v 정적 정합성(포트·assign·먹스·기본값) 문제 목록.
QStringList topConsistencyProblems(const DemuxResult& res);

}  // namespace apb_demux
