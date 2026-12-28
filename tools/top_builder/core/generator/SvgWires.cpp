#include "generator/SvgInternal.h"

namespace top {
namespace svgdetail {
namespace {
const char* const kOutColor = "#BF8700";

bool findDriver(const NetInfo& net, const DiagramLayout& lay,
                const QVector<ModuleSource>& mods, Pt& src) {
  for (const NetUse& use : net.uses) {
    if (use.subDirection != QLatin1String("output")) { continue; }
    return findPin(lay, mods, use, src);
  }
  return false;
}

int countInputUses(const NetInfo& net) {
  int n = 0;
  for (const NetUse& use : net.uses) {
    if (use.subDirection == QLatin1String("input")) { ++n; }
  }
  return n;
}

void emitOutputNet(const NetInfo& net, const DiagramLayout& lay,
                   const QVector<ModuleSource>& mods, int netIndex,
                   int seq, QString& out) {
  Pt src;
  if (!findDriver(net, lay, mods, src)) { return; }
  const PortGeom* pg = findPort(lay.outputs, netIndex);
  if (pg != nullptr) {
    const int ty = pg->y + 13;
    const int lane = 810 + (seq % 12) * 14;
    const QVector<Pt> pts = {{src.x, src.y}, {lane, src.y}, {lane, ty},
                             {1008, ty}};
    out += polyPath(pts, QString::fromLatin1(kOutColor));
  }
  for (const NetUse& use : net.uses) {
    if (use.subDirection != QLatin1String("input")) { continue; }
    Pt dst;
    if (!findPin(lay, mods, use, dst)) { continue; }
    out += bottomRoute(src, dst, lay.bottomY, seq++);
  }
}

void emitWireNet(const NetInfo& net, const DiagramLayout& lay,
                 const QVector<ModuleSource>& mods, int seq, QString& out) {
  Pt src;
  if (!findDriver(net, lay, mods, src)) { return; }
  for (const NetUse& use : net.uses) {
    if (use.subDirection != QLatin1String("input")) { continue; }
    Pt dst;
    if (!findPin(lay, mods, use, dst)) { continue; }
    out += bottomRoute(src, dst, lay.bottomY, seq++);
  }
}

}  // namespace

QString emitWires(const DiagramLayout& lay,
                  const QVector<ModuleSource>& modules,
                  const QVector<NetInfo>& nets) {
  QString out;
  int inSeq = 0;
  int outSeq = 0;
  int routeSeq = 0;
  for (int n = 0; n < nets.size(); ++n) {
    const NetInfo& net = nets.at(n);
    if (net.topType == "input") {
      emitInputNet(net, lay, modules, n, inSeq++, out);
      continue;
    }
    if (net.topType == "output") {
      emitOutputNet(net, lay, modules, n, outSeq++, out);
    } else if (isWireNetType(net.topType)) {
      emitWireNet(net, lay, modules, routeSeq, out);
    }
    routeSeq += countInputUses(net);
  }
  return out;
}

}  // namespace svgdetail
}  // namespace top
