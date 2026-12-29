#pragma once
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// 조건 열(USE_FPGA 등)의 ON 연결 넷 이름이 실제 Top 넷으로 선언됐는지,
// 아니면 리셋 복제 reg(기본 넷+1~4, 예: rstn1)인지 검사한다.
void checkCondNets(const QVector<ModuleSource>& modules,
                   const QVector<NetInfo>& nets,
                   QVector<SourceError>& errors);

}  // namespace top
