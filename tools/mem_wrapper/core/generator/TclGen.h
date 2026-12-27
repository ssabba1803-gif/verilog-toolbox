#pragma once
#include <QString>
#include <QVector>
#include "types/MemTypes.h"

namespace mem {

// create_<모듈명>_ip.tcl: Vivado에서 blk_mem_gen IP를 바로 만드는 스크립트.
// SDRAM/DRAM은 MIG/AXI 컨트롤러 구성 가이드 주석을 담은 스크립트.
QString generateTcl(const Config& cfg, const QVector<MemPort>& ports);

}  // namespace mem
