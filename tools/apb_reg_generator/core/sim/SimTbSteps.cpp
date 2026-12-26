#include <QString>
#include "sim/SimTbInternal.h"

namespace apb {
namespace sim {
namespace {

void emitResetChecks(const RtlDesign& design, const SimModel& model,
                     QString& out) {
  out += "    // 1) reset values\n";
  for (int word = 0; word < kAddressCount; word += kLanes) {
    if (!wordUsed(design, word)) { continue; }
    out += QString("    expect_word(%1, %2);\n")
               .arg(tbAddr9(word), tbData32(model.expectedWord(design, word)));
  }
}

void emitWalking(SimModel& model, const RtlDesign& design, int addr,
                 QString& out) {
  const RtlByte& byte = design.bytes.at(addr);
  if (!byte.used) { return; }
  const int mask = simWriteMask(byte);
  if (mask == 0) { return; }
  const int word = wordBase(addr);
  const int lane = byteLane(addr);
  const int shift = lane * kByteBits;
  out += QString("    // I2C addr %1: walking-1 / walking-0 (wmask %2)\n")
             .arg(addr).arg(hex2(mask));
  for (int b = 0; b < kByteBits; ++b) {
    if ((mask & (1 << b)) == 0) { continue; }
    emitSimWrite(model, design, word, 1u << (shift + b), 1 << lane, out);
  }
  for (int b = 0; b < kByteBits; ++b) {
    if ((mask & (1 << b)) == 0) { continue; }
    const quint32 data = static_cast<quint32>(mask & ~(1 << b)) << shift;
    emitSimWrite(model, design, word, data, 1 << lane, out);
  }
  // PSTRB=0이면 아무것도 바뀌지 않고, 이 레인만 켜면 이 레인만 바뀐다.
  emitSimWrite(model, design, word, 0xFFFFFFFFu, 0, out);
  emitSimWrite(model, design, word, 0xFFFFFFFFu, 1 << lane, out);
}

void emitProtectedWrites(SimModel& model, const RtlDesign& design,
                         QString& out) {
  out += "    // 3) Read Only / input bit protection (write all ones)\n";
  for (int word = 0; word < kAddressCount; word += kLanes) {
    if (!wordHasProtectedBits(design, word)) { continue; }
    emitSimWrite(model, design, word, 0xFFFFFFFFu, 0xF, out);
  }
}

}  // namespace

QString buildCheckSteps(const RtlDesign& design) {
  SimModel model(design);
  QString out;
  emitResetChecks(design, model, out);
  out += "    // 2) walking-1 / walking-0 / PSTRB lane masks\n";
  for (int addr = 0; addr < kAddressCount; ++addr) {
    emitWalking(model, design, addr, out);
  }
  emitProtectedWrites(model, design, out);
  return out;
}

}  // namespace sim
}  // namespace apb
