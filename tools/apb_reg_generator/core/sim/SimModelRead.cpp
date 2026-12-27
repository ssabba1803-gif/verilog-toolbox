#include "sim/SimTbInternal.h"
#include "generator/VerilogAccess.h"

namespace apb {
namespace sim {

// TB는 input 포트를 0으로 고정하므로 직접 읽는 input 비트는 0으로 본다.
// RC(읽으면 0으로 초기화) 비트는 이 read 뒤에 모델에서도 지운다.
quint32 SimModel::expectedWord(const RtlDesign& design, int word) {
  quint32 out = 0;
  for (int lane = 0; lane < kLanes; ++lane) {
    const int addr = word + lane;
    if (addr >= kAddressCount) { continue; }
    const RtlByte& byte = design.bytes.at(addr);
    if (!byte.used) { continue; }
    const int value = bytes[addr] & ~simInputMask(byte);
    out |= static_cast<quint32>(value) << (lane * kByteBits);
    const int rc = verilog::rcMask(byte);
    if (rc != 0) { bytes[addr] &= ~rc; }
  }
  return out;
}

}  // namespace sim
}  // namespace apb
