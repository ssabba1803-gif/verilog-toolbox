#include "generator/SvgInternal.h"
#include <QStringList>

namespace top {
namespace svgdetail {
namespace {
const char* const kColorInput = "#0969DA";
const char* const kColorWire = "#8250DF";
}  // namespace

const PortGeom* findPort(const QVector<PortGeom>& ports, int netIndex) {
  for (const PortGeom& p : ports) {
    if (p.netIndex == netIndex) { return &p; }
  }
  return nullptr;
}

bool findPin(const DiagramLayout& lay, const QVector<ModuleSource>& modules,
             const NetUse& use, Pt& out) {
  for (int i = 0; i < lay.modules.size() && i < modules.size(); ++i) {
    const ModuleSource& mod = modules.at(i);
    const int id = mod.instanceId > 0 ? mod.instanceId : mod.index;
    if (id != use.moduleIndex) { continue; }
    const ModuleGeom& g = lay.modules.at(i);
    for (int r = 0; r < mod.rows.size() && r < g.rowY.size(); ++r) {
      if (mod.rows.at(r).excelRow != use.excelRow) { continue; }
      out.y = g.rowY.at(r);
      const bool isIn = mod.rows.at(r).direction == QLatin1String("input");
      out.x = isIn ? g.x : g.x + g.w;
      return true;
    }
  }
  return false;
}

QString polyPath(const QVector<Pt>& pts, const QString& color) {
  QStringList parts;
  for (const Pt& p : pts) {
    parts << QString("%1,%2").arg(p.x).arg(p.y);
  }
  return QString("  <polyline points=\"%1\" fill=\"none\" stroke=\"%2\" "
                 "stroke-width=\"1.4\" stroke-linejoin=\"round\"/>\n")
      .arg(parts.join(" "), color);
}

QString bottomRoute(const Pt& src, const Pt& dst, int bottomY, int seq) {
  const int rx = 784 + (seq % 4) * 5;
  const int lx = 204 + (seq % 8) * 10;
  const int by = bottomY + 14 + seq * 8;
  const QVector<Pt> pts = {{src.x, src.y}, {rx, src.y}, {rx, by},
                           {lx, by}, {lx, dst.y}, {dst.x, dst.y}};
  return polyPath(pts, QString::fromLatin1(kColorWire));
}

void emitInputNet(const NetInfo& net, const DiagramLayout& lay,
                  const QVector<ModuleSource>& mods, int netIndex, int seq,
                  QString& out) {
  const PortGeom* pg = findPort(lay.inputs, netIndex);
  if (pg == nullptr) { return; }
  const int sy = pg->y + 13;
  const int lane = 280 + (seq % 8) * 14;
  for (const NetUse& use : net.uses) {
    Pt p;
    if (!findPin(lay, mods, use, p)) { continue; }
    const QVector<Pt> pts = {{192, sy}, {lane, sy}, {lane, p.y}, {p.x, p.y}};
    out += polyPath(pts, QString::fromLatin1(kColorInput));
  }
}

}  // namespace svgdetail
}  // namespace top
