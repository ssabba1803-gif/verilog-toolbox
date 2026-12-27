#include "sim/SimTbInternal.h"
#include "generator/VerilogAccess.h"
#include "generator/VerilogInternal.h"

namespace apb {
namespace sim {

int simWriteMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (b.mapped && !b.isInput && !b.readOnly) { mask |= (1 << k); }
  }
  return mask;
}

int simInputMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (verilog::isDirectInputBit(b)) { mask |= (1 << k); }
  }
  return mask;
}

int simMappedMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    if (byte.bits[k].mapped) { mask |= (1 << k); }
  }
  return mask;
}

SimModel::SimModel(const RtlDesign& design) : bytes(kAddressCount, 0) {
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (byte.used && verilog::usesStorage(byte)) {
      bytes[a] = byte.initial & 0xFF;
    }
  }
}

void SimModel::applyWrite(const RtlDesign& design, int word, quint32 data,
                          int strb) {
  for (int lane = 0; lane < kLanes; ++lane) {
    if ((strb & (1 << lane)) == 0) { continue; }
    const int addr = word + lane;
    if (addr < 0 || addr >= kAddressCount) { continue; }
    const RtlByte& byte = design.bytes.at(addr);
    if (!byte.used || !verilog::usesStorage(byte)) { continue; }
    const int rw = verilog::rwMask(byte);
    const int w1c = verilog::w1cMask(byte);
    if ((rw | w1c) == 0) { continue; }
    const int slice = static_cast<int>((data >> (lane * kByteBits)) & 0xFF);
    const int kept = (bytes[addr] & ~rw) | (slice & rw);
    bytes[addr] = kept & (0xFF ^ (slice & w1c));
  }
}

}  // namespace sim
}  // namespace apb
