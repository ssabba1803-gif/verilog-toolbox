#include "generator/CHeaderInternal.h"
#include <QStringList>
#include "generator/VerilogInternal.h"

namespace apb {
namespace cheader {

QString macroIdent(const QString& raw) {
  QString out;
  for (const QChar c : raw) {
    const ushort u = c.unicode();
    const bool alnum = (u < 128) &&
        (c.isLetterOrNumber());
    if (alnum) { out += c.toUpper(); }
    else { out += QLatin1Char('_'); }
  }
  if (out.isEmpty()) { return QStringLiteral("_"); }
  if (out.at(0).isDigit()) { out.prepend(QLatin1Char('_')); }
  return out;
}

QString defineLine(const QString& name, const QString& value) {
  return "#define " + name.leftJustified(40) + " " + value;
}

QString hexWord(quint32 value) {
  const QString digits =
      QString("%1").arg(value, 8, 16, QLatin1Char('0')).toUpper();
  return "0x" + digits + "u";
}

QString hexOffset3(int addr) {
  const QString digits =
      QString("%1").arg(addr, 3, 16, QLatin1Char('0')).toUpper();
  return "0x" + digits;
}

QString registerSection(const RtlDesign& design, const QString& prefix) {
  QStringList lines;
  lines << "/* ---- Registers: one per used I2C byte address ---- */";
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!byte.used) { continue; }
    const int word = wordBase(a);
    const int lane = byteLane(a);
    const int shift = lane * kByteBits;
    const bool storage = verilog::usesStorage(byte);
    const quint32 mask = 0xFFu << shift;
    const quint32 init = storage
        ? ((static_cast<quint32>(byte.initial) & 0xFFu) << shift)
        : 0u;
    const quint32 w1c =
        static_cast<quint32>(verilog::w1cMask(byte)) << shift;
    const quint32 rc =
        static_cast<quint32>(verilog::rcMask(byte)) << shift;
    const int ro = verilog::writeMask(byte) == 0 ? 1 : 0;
    const QString base = QString("%1_BYTE_%2")
        .arg(prefix).arg(a, 3, 10, QLatin1Char('0'));
    lines << QString("/* I2C addr %1, lane %2, PADDR %3 */")
                 .arg(a).arg(lane).arg(hexOffset3(word));
    lines << defineLine(base + "_ADDR", hexOffset3(word) + "u");
    lines << defineLine(base + "_SHIFT", QString("%1u").arg(shift));
    lines << defineLine(base + "_MASK", hexWord(mask));
    lines << defineLine(base + "_INIT", hexWord(init));
    lines << defineLine(base + "_RO", QString("%1u").arg(ro));
    lines << defineLine(base + "_W1C", hexWord(w1c));
    lines << defineLine(base + "_RC", hexWord(rc));
  }
  if (lines.size() == 1) {
    lines << "/* (no used register addresses) */";
  }
  return lines.join("\n");
}

}  // namespace cheader
}  // namespace apb
