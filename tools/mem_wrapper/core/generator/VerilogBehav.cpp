#include "generator/VerilogInternal.h"

namespace mem {
namespace vgen {

QString behavBlock(const Config& cfg, const QVector<MemPort>& ports) {
  if (cfg.memoryType == QLatin1String("SRAM_1P")) {
    return sram1pModel(cfg, ports);
  }
  if (cfg.memoryType == QLatin1String("SRAM_2P")) {
    return sram2pModel(cfg, ports);
  }
  if (cfg.memoryType == QLatin1String("ROM")) {
    return romModel(cfg, ports);
  }
  return ctrlModel(cfg, ports);
}

}  // namespace vgen
}  // namespace mem
