#pragma once
#include "types/DemuxTypes.h"

namespace apb_demux {

// 검증을 통과한(res.ok) 결과로 global_define.vh 와 SubTop별 모듈을 만든다.
void generateArtifacts(DemuxResult& res);

}  // namespace apb_demux
