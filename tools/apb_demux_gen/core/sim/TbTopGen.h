#pragma once
#include <QString>
#include "types/DemuxTypes.h"

namespace apb_demux {

// apb_demux_top.v 동적 검증용 테스트벤치(tb_apb_demux_top.v).
QString topTestbenchFileName();
QString buildTopTestbench(const DemuxResult& res);

}  // namespace apb_demux
