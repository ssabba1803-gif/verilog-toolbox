#pragma once
#include "types/RtlDesign.h"

namespace apb::verilog {

// 지연 쓰기 동작을 가진 비트(RW): PSTRB 레인에 PWDATA 값을 그대로 쓴다.
inline int rwMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (b.mapped && !b.isInput && b.access == Access::RW) {
      mask |= (1 << k);
    }
  }
  return mask;
}

// W1C: 1을 쓰면 0으로 지워지는 비트(입력 신호면 하드웨어 set 가능).
inline int w1cMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (b.mapped && b.access == Access::W1C) { mask |= (1 << k); }
  }
  return mask;
}

// RC: 읽으면 0으로 초기화되는 비트.
inline int rcMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (b.mapped && b.access == Access::RC) { mask |= (1 << k); }
  }
  return mask;
}

inline int inputSetMask(const RtlByte& byte) {
  int mask = 0;
  for (int k = 0; k < kByteBits; ++k) {
    const RtlBit& b = byte.bits[k];
    if (b.mapped && b.isInput && b.access == Access::W1C) {
      mask |= (1 << k);
    }
  }
  return mask;
}

// APB 쓰기로 값이 바뀌는 비트(RW + W1C).
inline int writeMask(const RtlByte& byte) {
  return rwMask(byte) | w1cMask(byte);
}

// 이 비트가 저장 레지스터(r_NNN)에 담기는지: 내부 비트, RO, 또는
// 입력이지만 W1C/RC로 상태를 보관하는 비트.
inline bool isStoredBit(const RtlBit& b) {
  if (!b.mapped) { return false; }
  if (!b.isInput) { return true; }
  return b.access == Access::W1C || b.access == Access::RC;
}

inline bool usesStorage(const RtlByte& byte) {
  if (!byte.used) { return false; }
  for (int k = 0; k < kByteBits; ++k) {
    if (isStoredBit(byte.bits[k])) { return true; }
  }
  return false;
}

inline bool isDirectInputBit(const RtlBit& b) {
  return b.mapped && b.isInput &&
         (b.access == Access::RW || b.access == Access::RO);
}

}  // namespace apb::verilog
