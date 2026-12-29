#pragma once
#include "types/DemuxTypes.h"

namespace apb_demux {

// 전체 행을 합친 global_define.vh 텍스트:
//   `define APB_<ALG>_BASE 16'hXXXX
//   `define APB_<ALG>_END  16'hYYYY
QString buildGlobalDefine(const DemuxResult& res);

}  // namespace apb_demux
