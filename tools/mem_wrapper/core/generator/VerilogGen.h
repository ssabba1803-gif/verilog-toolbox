#pragma once
#include <QString>
#include <QVector>
#include "types/MemTypes.h"

namespace mem {

// <모듈명>.v: FPGA_MEM(Xilinx IP 인스턴스) / else(순수 Verilog-2001 모델).
QString generateVerilog(const Config& cfg, const QVector<MemPort>& ports);

}  // namespace mem
