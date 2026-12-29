#include "verify/L2Internal.h"
#include "verify/ExpectedTable.h"

namespace top::verify::l2detail {

void collectTopPorts(const BuildResult& b, Model& m) {
  for (const NetInfo& n : b.nets) {
    if (n.topType != QLatin1String("input") &&
        n.topType != QLatin1String("output")) {
      continue;
    }
    int w = 0;
    if (!parseWidthInt(n.bitDepth, w)) {
      m.unresolved = true;
      m.unresolvedNotes << QString("%1(%2)").arg(n.name, n.bitDepth);
      continue;
    }
    TopPort p;
    p.name = n.name;
    p.dir = n.topType;
    p.width = w;
    m.topPorts.append(p);
    if (n.topType != QLatin1String("input")) { continue; }
    for (int bit = 0; bit < w; ++bit) {
      const QString ref = bitTextRef(n.name, bit, w);
      addDriver(m, netKey(n.name, bit), ref, n.name, w, ref);
    }
  }
}

void collectStubOutputs(const ExpectedTable& exp, Model& m) {
  for (const ExpPort& p : exp.ports) {
    if (p.kind == QLatin1String("top_logic") ||
        p.dir != QLatin1String("output")) {
      continue;
    }
    if (!p.widthKnown) {
      m.unresolved = true;
      m.unresolvedNotes << QString("%1.%2(%3)")
          .arg(p.instance, p.port, p.rawWidth);
      continue;
    }
    if (p.openNc) {
      m.skippedBits += p.width;
      continue;
    }
    const QString base = QString("dut.%1.%2").arg(p.instance, p.port);
    const QString labelBase = p.instance + "." + p.port;
    for (int b = 0; b < p.width; ++b) {
      const QString net = p.netName.value(b);
      if (net.isEmpty()) { continue; }
      const QString label = bitTextRef(labelBase, b, p.width);
      addDriver(m, netKey(net, p.netBit.value(b)),
                bitTextRef(base, b, p.width),
                base, p.width, label);
    }
  }
}

}  // namespace top::verify::l2detail
