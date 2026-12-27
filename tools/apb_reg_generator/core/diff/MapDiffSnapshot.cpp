#include "diff/MapDiffInternal.h"
#include <QStringList>
#include <algorithm>

namespace apb {
namespace mapdiff {

QMap<QString, SignalMap> snapshot(const RtlDesign& design) {
  QMap<QString, SignalMap> out;
  for (const RtlSignal& sig : design.ports) {
    SignalMap m;
    m.name = sig.name;
    m.direction = sig.direction;
    out.insert(sig.name, m);
  }
  for (int a = 0; a < kAddressCount; ++a) {
    const RtlByte& byte = design.bytes.at(a);
    if (!byte.used) { continue; }
    for (int k = 0; k < kByteBits; ++k) {
      const RtlBit& bit = byte.bits[k];
      if (!bit.mapped) { continue; }
      SignalMap& m = out[bit.signal];
      m.name = bit.signal;
      if (!m.access.contains(a)) { m.access.insert(a, bit.access); }
      m.resets.insert(a, byte.initial);
      m.bits.insert(bit.sigBit, BitLoc{a, k});
    }
  }
  for (SignalMap& m : out) {
    if (m.direction.isEmpty()) { m.direction = QStringLiteral("internal"); }
  }
  return out;
}

bool bitsMoved(const SignalMap& a, const SignalMap& b) {
  if (a.bits.keys() != b.bits.keys()) { return true; }
  for (auto it = a.bits.constBegin(); it != a.bits.constEnd(); ++it) {
    const BitLoc x = it.value();
    const BitLoc y = b.bits.value(it.key());
    if (x.addr != y.addr || x.regBit != y.regBit) { return true; }
  }
  return false;
}

bool accessDiffers(const SignalMap& a, const SignalMap& b) {
  return accessText(a) != accessText(b);
}

bool resetDiffers(const SignalMap& a, const SignalMap& b) {
  QList<int> va;
  QList<int> vb;
  for (const int v : a.resets) { va.append(v); }
  for (const int v : b.resets) { vb.append(v); }
  std::sort(va.begin(), va.end());
  std::sort(vb.begin(), vb.end());
  return va != vb;
}

}  // namespace mapdiff
}  // namespace apb
