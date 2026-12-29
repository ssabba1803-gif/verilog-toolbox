#pragma once
#include "types/DemuxTypes.h"

namespace apb_demux {

// 중복 Algorithm(대소문자 무시: Define 이름 충돌)과 SubTop 대소문자 충돌 검사.
void markDuplicates(DemuxResult& res);

}  // namespace apb_demux
