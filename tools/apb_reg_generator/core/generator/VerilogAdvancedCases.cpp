#include <QStringList>
#include "generator/VerilogInternal.h"
#include "generator/VerilogParts.h"

namespace apb::verilog {
namespace {

QString advWordKey(int word) {
  const QString digits =
      QString("%1").arg(word, 3, 16, QLatin1Char('0')).toUpper();
  return QString("9'h") + digits;
}

}  // namespace

QString advancedWriteStatement(const RtlByte& byte, int lane) {
  const QString reg = storageName(byte.address);
  const QString pw = pwSlice(lane);
  const int rw = rwMask(byte);
  const int w1c = w1cMask(byte);
  if (w1c == 0 && rw == 0xFF) { return reg + " <= " + pw + ";"; }
  if (w1c == 0) {
    return reg + " <= (" + reg + " & " + hex8((~rw) & 0xFF) + ") | (" + pw +
           " & " + hex8(rw) + ");";
  }
  return reg + " <= ((" + reg + " & " + hex8((~rw) & 0xFF) + ") | (" + pw +
         " & " + hex8(rw) + ")) & (8'hFF ^ (" + pw + " & " + hex8(w1c) +
         "));";
}

QString advancedWriteCases(const RtlDesign& design) {
  QStringList lines;
  for (int word = 0; word < kAddressCount; word += kLanes) {
    QStringList body;
    for (int lane = 0; lane < kLanes; ++lane) {
      const int addr = word + lane;
      if (addr >= kAddressCount) { continue; }
      const RtlByte& byte = design.bytes.at(addr);
      if (!byte.used || writeMask(byte) == 0) { continue; }
      body << QString("          if (PSTRB[%1]) %2")
                  .arg(lane).arg(advancedWriteStatement(byte, lane));
    }
    if (body.isEmpty()) { continue; }
    lines << QString("        %1: begin").arg(advWordKey(word));
    lines << body;
    lines << "        end";
  }
  return lines.join("\n");
}

QString advancedReadCases(const RtlDesign& design) {
  QStringList lines;
  for (int word = 0; word < kAddressCount; word += kLanes) {
    QStringList body;
    for (int lane = 0; lane < kLanes; ++lane) {
      const int addr = word + lane;
      if (addr >= kAddressCount) { continue; }
      const RtlByte& byte = design.bytes.at(addr);
      const int rc = rcMask(byte);
      if (!byte.used || rc == 0) { continue; }
      body << QString("          %1 <= %1 & %2;")
                  .arg(storageName(addr), hex8((~rc) & 0xFF));
    }
    if (body.isEmpty()) { continue; }
    lines << QString("        %1: begin").arg(advWordKey(word));
    lines << body;
    lines << "        end";
  }
  return lines.join("\n");
}

QString advancedInputSets(const RtlDesign& design) {
  QStringList lines;
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    const int mask = inputSetMask(byte);
    if (!byte.used || mask == 0) { continue; }
    for (int k = 0; k < kByteBits; ++k) {
      const RtlBit& bit = byte.bits[k];
      if ((mask & (1 << k)) == 0) { continue; }
      const RtlSignal* sig = findSignal(design, bit.signal);
      if (sig == nullptr) { continue; }
      lines << QString("      if (%1) %2[%3] <= 1'b1;")
                   .arg(bitRef(*sig, bit.sigBit), storageName(a))
                   .arg(k);
    }
  }
  return lines.join("\n");
}
}  // namespace apb::verilog
