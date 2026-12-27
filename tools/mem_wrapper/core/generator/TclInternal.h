#pragma once
#include <QString>
#include <QStringList>
#include "types/MemTypes.h"

namespace mem {
namespace tgen {

// blk_mem_gen set_property -dict 항목들("CONFIG.xxx {값}").
QStringList blockRamProps(const Config& cfg, const QVector<MemPort>& ports);

// SDRAM/DRAM 컨트롤러(MIG/AXI) 구성 가이드 Tcl.
QString controllerTcl(const Config& cfg);

}  // namespace tgen
}  // namespace mem
