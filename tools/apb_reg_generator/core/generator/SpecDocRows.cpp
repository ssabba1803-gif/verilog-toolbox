#include "generator/SpecDocInternal.h"
#include "generator/VerilogInternal.h"
#include "validator/IdentifierRules.h"

namespace apb {
namespace specdoc {

QString rangeText(int msb, int lsb) {
  if (msb == lsb) { return QString("[%1]").arg(msb); }
  return QString("[%1:%2]").arg(msb).arg(lsb);
}

QString initHex(int byteInit) {
  return QStringLiteral("0x") +
      QString("%1").arg(byteInit & 0xFF, 2, 16, QLatin1Char('0')).toUpper();
}

QString wordHex(int word) {
  return QString("0x") + QString("%1").arg(word, 3, 16, QLatin1Char('0'))
      .toUpper();
}

namespace {

bool sameRun(const RtlBit& cur, const RtlBit& next, bool reserved) {
  if ((!next.mapped) != reserved) { return false; }
  if (reserved) { return true; }
  return next.signal == cur.signal && next.isInput == cur.isInput &&
      next.access == cur.access && next.sigBit == cur.sigBit - 1;
}

QString directionText(const RtlDesign& design, const RtlBit& bit) {
  if (!bit.mapped) { return "-"; }
  if (bit.isInput) { return "input"; }
  const RtlSignal* sig = verilog::findSignal(design, bit.signal);
  const QString name = regInternalName(bit.signal);
  if (sig != nullptr && sig->direction == QLatin1String("output")) {
    return "output (" + name + ")";
  }
  return "internal (" + name + ")";
}

}  // namespace

QVector<SpecRow> collectRows(const RtlDesign& design) {
  QVector<SpecRow> rows;
  for (int word = 0; word < kAddressCount; word += kLanes) {
    for (int lane = 0; lane < kLanes; ++lane) {
      const int addr = word + lane;
      const RtlByte& byte = design.bytes.at(addr);
      if (!byte.used) { continue; }
      int k = kByteBits - 1;
      while (k >= 0) {
        const RtlBit& top = byte.bits[k];
        const bool reserved = !top.mapped;
        int lo = k;
        while (lo > 0 &&
               sameRun(byte.bits[lo], byte.bits[lo - 1], reserved)) {
          --lo;
        }
        SpecRow row;
        row.word = word;
        row.addr = addr;
        row.lane = lane;
        row.bits = rangeText(k, lo);
        row.reserved = reserved;
        row.signal = reserved ? QStringLiteral("reserved") : top.signal;
        if (!reserved) {
          row.signal += rangeText(top.sigBit, byte.bits[lo].sigBit);
        }
        row.direction = directionText(design, top);
        row.readOnly = reserved ? QStringLiteral("-")
                                : (top.readOnly ? QStringLiteral("O")
                                                : QStringLiteral("X"));
        row.access = reserved ? QStringLiteral("-")
                              : QString::fromLatin1(accessName(top.access));
        row.init = initHex(byte.initial);
        rows.append(row);
        k = lo - 1;
      }
    }
  }
  return rows;
}

}  // namespace specdoc
}  // namespace apb
