#pragma once
#include <QString>
#include <atomic>
#include "sim/VerifyRunner.h"
#include "types/DemuxTypes.h"

namespace apb_demux {

// apb_demux_top.v를 정적(iverilog·verilator) + 동적(vvp)으로 검증해
// rep에 결과를 추가한다. 테스트벤치·.vvp 작업 파일은 workDir에 만든다.
void appendTopVerify(const DemuxResult& res, const QString& outDir,
                     const QString& workDir, const std::atomic<bool>* cancel,
                     VerifyReport& rep);

}  // namespace apb_demux
