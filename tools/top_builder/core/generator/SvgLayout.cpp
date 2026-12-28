#include "generator/SvgInternal.h"
#include <algorithm>

namespace top {
namespace svgdetail {
namespace {

int countBottomRoutes(const QVector<NetInfo>& nets) {
  int count = 0;
  for (const NetInfo& net : nets) {
    if (!isWireNetType(net.topType) && net.topType != "output") { continue; }
    for (const NetUse& use : net.uses) {
      if (use.subDirection == "input") { ++count; }
    }
  }
  return count;
}

void addPorts(const QVector<NetInfo>& nets, QVector<PortGeom>& inputs,
              QVector<PortGeom>& outputs) {
  for (int n = 0; n < nets.size(); ++n) {
    const NetInfo& net = nets.at(n);
    if (net.topType != "input" && net.topType != "output") { continue; }
    QVector<PortGeom>& target = net.topType == "input" ? inputs : outputs;
    PortGeom pg;
    pg.netIndex = n;
    pg.name = net.name;
    pg.width = net.bitDepth;
    pg.y = kTopStart + target.size() * kPortPitch;
    target.append(pg);
  }
}

}  // namespace

DiagramLayout layoutDiagram(const QVector<ModuleSource>& modules,
                            const QVector<NetInfo>& nets) {
  DiagramLayout lay;
  addPorts(nets, lay.inputs, lay.outputs);
  const int portCount =
      static_cast<int>(std::max(lay.inputs.size(), lay.outputs.size()));
  int bottom = kTopStart + portCount * kPortPitch;
  int modY = kTopStart;
  for (int m = 0; m < modules.size(); ++m) {
    const ModuleSource& mod = modules.at(m);
    ModuleGeom g;
    g.moduleIndex = m;
    g.x = lay.boxX;
    g.w = lay.boxW;
    g.y = modY;
    const int rows = static_cast<int>(mod.rows.size());
    g.h = kHeaderH + rows * kRowH + 8;
    for (int r = 0; r < rows; ++r) {
      g.rowY.append(g.y + kHeaderH + r * kRowH + kRowH / 2);
    }
    lay.modules.append(g);
    modY += g.h + 26;
    bottom = std::max(bottom, modY);
  }
  lay.bottomY = modY;
  lay.bottomRoutes = countBottomRoutes(nets);
  lay.height = std::max(bottom, lay.bottomY) + 14 +
               lay.bottomRoutes * 8 + 34;
  return lay;
}

}  // namespace svgdetail
}  // namespace top
