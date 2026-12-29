#pragma once
#include <QString>
#include <QStringList>
#include "types/DemuxTypes.h"

namespace apb_demux {

// 상위 디먹스 모듈 apb_demux_top.v (SubTop별 원-핫 선택 + 응답 먹스).
QString topModuleName();
QString topFileName();
QString buildTopVerilog(const DemuxResult& res);

// Top에서 매칭할 고유 슬레이브가 0개인 SubTop(ALL/다중 공통만 포함).
QStringList zeroUniqueSubTops(const DemuxResult& res);

}  // namespace apb_demux
