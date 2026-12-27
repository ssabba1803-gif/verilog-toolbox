#include "roles/RoleTable.h"

namespace mem {
namespace {

QVector<RoleDef> sram1p() {
  return {{"clka", "input", WidthKind::One, true},
          {"ena", "input", WidthKind::One, false},
          {"wea", "input", WidthKind::One, true},
          {"addra", "input", WidthKind::Addr, true},
          {"dina", "input", WidthKind::Data, true},
          {"douta", "output", WidthKind::Data, true}};
}

QVector<RoleDef> sram2p() {
  return {{"clka", "input", WidthKind::One, true},
          {"ena", "input", WidthKind::One, false},
          {"wea", "input", WidthKind::One, true},
          {"addra", "input", WidthKind::Addr, true},
          {"dina", "input", WidthKind::Data, true},
          {"clkb", "input", WidthKind::One, true},
          {"enb", "input", WidthKind::One, false},
          {"addrb", "input", WidthKind::Addr, true},
          {"doutb", "output", WidthKind::Data, true}};
}

QVector<RoleDef> rom() {
  return {{"clka", "input", WidthKind::One, true},
          {"ena", "input", WidthKind::One, false},
          {"addra", "input", WidthKind::Addr, true},
          {"douta", "output", WidthKind::Data, true}};
}

QVector<RoleDef> controller() {
  return {{"clk", "input", WidthKind::One, true},
          {"rst", "input", WidthKind::One, true},
          {"en", "input", WidthKind::One, false},
          {"we", "input", WidthKind::One, true},
          {"addr", "input", WidthKind::Addr, true},
          {"wdata", "input", WidthKind::Data, true},
          {"rdata", "output", WidthKind::Data, true},
          {"valid", "output", WidthKind::One, true}};
}

}  // namespace

const QVector<RoleDef>& rolesFor(const QString& memoryType) {
  static const QVector<RoleDef> k1p = sram1p();
  static const QVector<RoleDef> k2p = sram2p();
  static const QVector<RoleDef> kRom = rom();
  static const QVector<RoleDef> kCtrl = controller();
  if (memoryType == QLatin1String("SRAM_1P")) { return k1p; }
  if (memoryType == QLatin1String("SRAM_2P")) { return k2p; }
  if (memoryType == QLatin1String("ROM")) { return kRom; }
  if (memoryType == QLatin1String("SDRAM") ||
      memoryType == QLatin1String("DRAM")) {
    return kCtrl;
  }
  static const QVector<RoleDef> kEmpty;
  return kEmpty;
}

bool memoryTypeKnown(const QString& memoryType) {
  return !rolesFor(memoryType).isEmpty();
}

}  // namespace mem
