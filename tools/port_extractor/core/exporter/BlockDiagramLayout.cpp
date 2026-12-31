#include <algorithm>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {

SideLayout layoutSide(const std::vector<const PortInfo*>& ports,
                      double top, double height) {
  SideLayout lay;
  const double n = static_cast<double>(ports.size());
  if (ports.empty() || height <= 0.0) { return lay; }
  lay.rowH = std::min(30.0, height / n);
  const double total = lay.rowH * n;
  const double y0 = top + (height - total) / 2.0;
  lay.font = std::max(4.0, std::min(15.0, lay.rowH * 0.66));
  for (size_t i = 0; i < ports.size(); ++i) {
    SideRow row;
    row.p = ports[i];
    row.rowH = lay.rowH;
    row.font = lay.font;
    row.cy = y0 + lay.rowH * (static_cast<double>(i) + 0.5);
    row.showPill = lay.rowH >= 14.0;
    row.showNet = lay.rowH >= 16.0;
    lay.rows.push_back(row);
  }
  return lay;
}

}  // namespace bd
}  // namespace vpe
