#include <QMap>
#include "generator/CHeaderInternal.h"

namespace apb {
namespace cheader {
namespace {

struct BitRef {
  int addr = -1;
  int k = 0;
  bool readOnly = false;
  bool isInput = false;
  int initial = 0;
};

QMap<int, QVector<BitRef>> groupByWord(const RtlDesign& design,
                                       const QString& signal) {
  QMap<int, QVector<BitRef>> byWord;
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!byte.used) { continue; }
    for (int k = 0; k < kByteBits; ++k) {
      const RtlBit& bit = byte.bits[k];
      if (!bit.mapped || bit.signal != signal) { continue; }
      BitRef ref;
      ref.addr = a;
      ref.k = k;
      ref.readOnly = bit.readOnly;
      ref.isInput = bit.isInput;
      ref.initial = byte.initial;
      byWord[wordBase(a)].append(ref);
    }
  }
  return byWord;
}

void addSegment(const QVector<BitRef>& bits, int word,
                const QString& base, QStringList& lines) {
  quint32 mask = 0;
  quint32 init = 0;
  int shift = kWordBits;
  int ro = 1;
  for (const BitRef& ref : bits) {
    const int pos = byteLane(ref.addr) * kByteBits + ref.k;
    mask |= (1u << pos);
    if (pos < shift) { shift = pos; }
    if (!ref.isInput && ((ref.initial >> ref.k) & 1)) {
      init |= (1u << pos);
    }
    if (!ref.readOnly && !ref.isInput) { ro = 0; }
  }
  lines << defineLine(base + "_ADDR", hexOffset3(word) + "u");
  lines << defineLine(base + "_SHIFT", QString("%1u").arg(shift));
  lines << defineLine(base + "_MASK", hexWord(mask));
  lines << defineLine(base + "_INIT", hexWord(init));
  lines << defineLine(base + "_RO", QString("%1u").arg(ro));
}

}  // namespace

QString signalSection(const RtlDesign& design, const QString& prefix) {
  QStringList lines;
  lines << "/* ---- Signals: ports and internal REG_* registers ---- */";
  QSet<QString> used = usedMacroBases(prefix, design);
  for (const RtlSignal& sig : design.ports) {
    const QMap<int, QVector<BitRef>> byWord = groupByWord(design, sig.name);
    if (byWord.isEmpty()) { continue; }
    const QString ident = uniqueSignalIdent(prefix, sig.name,
                                            byWord.keys(), used);
    const QString dir = sig.direction == QLatin1String("input")
        ? QStringLiteral("input, big-endian across I2C addresses")
        : sig.direction;
    bool first = true;
    for (auto it = byWord.constBegin(); it != byWord.constEnd(); ++it) {
      QString base = prefix + "_" + ident;
      if (byWord.size() > 1) {
        base += "_W" + hexOffset3(it.key()).mid(2);
      }
      if (first) {
        lines << QString("/* %1: %2 */").arg(commentSafe(sig.name), dir);
        first = false;
      }
      addSegment(it.value(), it.key(), base, lines);
    }
  }
  return lines.join("\n");
}

}  // namespace cheader
}  // namespace apb
