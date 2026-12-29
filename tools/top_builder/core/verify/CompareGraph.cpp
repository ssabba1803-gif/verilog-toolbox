#include <QMap>
#include "verify/VerifyCompare.h"
namespace top::verify {
namespace graphdetail {
struct Uses {
  QStringList drivers;
  QStringList loads;
  int line = 0;
};
using BitMap = QMap<int, Uses>;
Status usesStatus(const Uses& u) {
  if (u.drivers.size() >= 2) { return Status::Multi; }
  if (u.drivers.isEmpty() && !u.loads.isEmpty()) { return Status::Undriven; }
  return Status::Pass;
}
void addInstanceUses(const RawTop& raw, QMap<QString, BitMap>& byNet) {
  for (const ActualInstance& ai : raw.instances) {
    for (const ActualPort& ap : ai.ports) {
      for (int j = 0; j < ap.bits.size(); ++j) {
        const ConnBit& b = ap.bits.at(j);
        if (b.kind != ConnBit::Net) { continue; }
        Uses& u = byNet[b.net][b.bit];
        const QString label =
            QString("%1.%2%3").arg(ai.name, ap.name, bitText(j, j));
        if (ap.dir == QLatin1String("output")) { u.drivers << label; }
        else { u.loads << label; }
        if (u.line == 0) { u.line = ap.line; }
      }
    }
  }
}
void addTopUses(const RawTop& raw, QMap<QString, BitMap>& byNet) {
  for (const TopPortDecl& d : raw.topPorts) {
    for (int b = 0; b < d.width; ++b) {
      Uses& u = byNet[d.name][b];
      const QString label =
          QString("Top 포트 %1%2").arg(d.name, bitText(b, b));
      if (d.dir == QLatin1String("input")) { u.drivers << label; }
      if (d.dir == QLatin1String("output")) { u.loads << label; }
    }
  }
}
void addGraphRow(VerifyResult& res, const QString& net, Status st,
                 int lo, int hi, const Uses& u) {
  VerifyRow r;
  r.status = st;
  r.port = net;
  r.kind = QStringLiteral("graph");
  r.portBits = bitText(hi, lo);
  r.bitCount = hi - lo + 1;
  r.topLine = u.line;
  if (st == Status::Multi) {
    r.expected = QStringLiteral("구동원 1개");
    r.actual = QString("구동원 %1개").arg(u.drivers.size());
    r.message = "같은 Top 네트 다중 구동: " + u.drivers.join(", ");
  } else {
    r.expected = QStringLiteral("구동원 있음");
    r.actual = QStringLiteral("구동원 0개");
    r.message = "구동원 없음 — 사용처: " + u.loads.join(", ");
  }
  addRow(res, r);
}
}  // namespace graphdetail
void analyzeNetGraph(const RawTop& raw, const QSet<QString>& logicNets,
                     VerifyResult& res) {
  using namespace graphdetail;
  QMap<QString, BitMap> byNet;
  addInstanceUses(raw, byNet);
  addTopUses(raw, byNet);
  for (auto it = byNet.constBegin(); it != byNet.constEnd(); ++it) {
    if (logicNets.contains(it.key())) { continue; }
    const BitMap& bm = it.value();
    const QList<int> bits = bm.keys();
    int i = 0;
    while (i < bits.size()) {
      const Status st = usesStatus(bm.value(bits.at(i)));
      if (st == Status::Pass) { ++i; continue; }
      int j = i;
      while (j + 1 < bits.size() && bits.at(j + 1) == bits.at(j) + 1 &&
             usesStatus(bm.value(bits.at(j + 1))) == st) {
        ++j;
      }
      addGraphRow(res, it.key(), st, bits.at(i), bits.at(j),
                  bm.value(bits.at(i)));
      i = j + 1;
    }
  }
}
}  // namespace top::verify
