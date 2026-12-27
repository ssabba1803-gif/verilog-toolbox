#include "generator/SvgInternal.h"

namespace top {
namespace svgdetail {
namespace {

QString rowLabel(const InputRow& row) {
  if (row.isNc) { return row.signal + " : NC"; }
  if (row.isConst) { return row.signal + " : " + row.topNet; }
  return row.signal + " : " + row.bitDepth;
}

QString rowColor(const InputRow& row) {
  if (row.isNc || row.isConst) { return QStringLiteral("#8C959F"); }
  if (row.direction == QLatin1String("input")) {
    return QStringLiteral("#0550AE");
  }
  return QStringLiteral("#9A6700");
}

}  // namespace

QString emitPorts(const DiagramLayout& lay) {
  QString out;
  for (const PortGeom& p : lay.inputs) {
    out += svgRect(24, p.y, 168, 26, "#EEF6FF", "#0969DA", 8);
    out += svgText(34, p.y + 17, p.name + " : " + p.width, "#0550AE", 11,
                   false, "start");
  }
  for (const PortGeom& p : lay.outputs) {
    out += svgRect(1008, p.y, 168, 26, "#FFF4E5", "#BF8700", 8);
    out += svgText(1018, p.y + 17, p.name + " : " + p.width, "#9A6700", 11,
                   false, "start");
  }
  return out;
}

QString emitModules(const DiagramLayout& lay,
                    const QVector<ModuleSource>& modules) {
  QString out;
  for (int i = 0; i < lay.modules.size() && i < modules.size(); ++i) {
    const ModuleGeom& g = lay.modules.at(i);
    const ModuleSource& mod = modules.at(i);
    out += svgRect(g.x, g.y, g.w, g.h, "#FFFFFF", "#57606A", 8);
    out += svgRect(g.x, g.y, g.w, kHeaderH, "#EAF7D8", "#6E9F2E", 8);
    const QString title = mod.moduleName + " · " + mod.instanceName;
    out += svgText(g.x + 10, g.y + 19, title, "#1F2328", 12, true, "start");
    if (mod.bypass) {
      out += svgText(g.x + g.w - 10, g.y + 18, "bypass", "#9A6700", 10,
                     true, "end");
    }
    for (int r = 0; r < mod.rows.size() && r < g.rowY.size(); ++r) {
      const InputRow& row = mod.rows.at(r);
      const int cy = g.rowY.at(r);
      const bool isIn = row.direction == QLatin1String("input");
      const int labelX = isIn ? g.x + 12 : g.x + g.w - 12;
      out += svgText(labelX, cy + 4, rowLabel(row), rowColor(row), 11,
                     false, isIn ? "start" : "end");
      const int px = isIn ? g.x - 3 : g.x + g.w - 3;
      out += svgRect(px, cy - 3, 6, 6, "#FFFFFF", "#57606A", 1);
    }
  }
  return out;
}

}  // namespace svgdetail
}  // namespace top
