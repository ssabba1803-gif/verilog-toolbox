#pragma once
#include "types/DemuxTypes.h"

namespace apb_demux {

// 같은 SubTop 안에서 주소 범위가 겹치는 행을 표시한다(다른 SubTop은 별도
// 모듈이므로 겹쳐도 됩니다).
void markOverlaps(DemuxResult& res);

}  // namespace apb_demux
