#pragma once
#include <QStringList>
#include "types/DemuxTypes.h"

namespace apb_demux {

// 생성된 global_define.vh 매크로와 각 모듈의 포트/assign/먹스가 행과
// 정확히 맞는지 텍스트 수준으로 점검한다(문제가 없으면 빈 목록).
QStringList staticConsistencyProblems(const DemuxResult& res);

}  // namespace apb_demux
