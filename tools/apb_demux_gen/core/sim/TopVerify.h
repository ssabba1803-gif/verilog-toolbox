#pragma once
#include <QString>
#include "sim/VerifyRunner.h"
#include "types/DemuxTypes.h"

namespace apb_demux {

// apb_demux_top.v를 정적(iverilog·verilator) + 동적(vvp)으로 검증해
// rep에 결과를 추가한다.
void appendTopVerify(const DemuxResult& res, const QString& outDir,
                     VerifyReport& rep);

}  // namespace apb_demux
