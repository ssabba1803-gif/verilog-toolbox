#include <algorithm>
#include "generator/DePselInternal.h"

namespace top {
namespace dsvg {

// zone 0(PSEL 공급)은 버스 위, zone 2(APB 전용)는 파이프라인 아래
// 별도 행에 배치하고 버스·캔버스 치수를 정한다.
void placeBusZones(Drawn& d) {
  QVector<int> topIds;
  QVector<int> botIds;
  double contentRight = 0.0;
  double contentBottom = d.pipeBottom;
  for (int i = 0; i < d.nodes.size(); ++i) {
    const NodeBox& nb = d.nodes[i];
    if (nb.zone == 0) { topIds.append(i); }
    if (nb.zone == 2) { botIds.append(i); }
    if (nb.zone == 1) {
      contentRight = std::max(contentRight, nb.x + nb.w);
    }
  }
  for (int k = 0; k < topIds.size(); ++k) {
    NodeBox& nb = d.nodes[topIds[k]];
    nb.w = kBoxW;
    nb.h = kZoneH;
    nb.x = kLeft + 12.0 + k * (kBoxW + 36.0);
    nb.y = kTopY;
    contentRight = std::max(contentRight, nb.x + nb.w);
  }
  const double splitY = d.pipeBottom + 26.0;
  d.splitY = botIds.isEmpty() ? 0.0 : splitY;
  const double botY = splitY + 60.0;
  d.rowLineY = botY - 30.0;
  for (int k = 0; k < botIds.size(); ++k) {
    NodeBox& nb = d.nodes[botIds[k]];
    nb.w = kBoxW;
    nb.h = kZoneH;
    nb.x = kLeft + 44.0 + k * (kBoxW + 44.0);
    nb.y = botY;
    contentRight = std::max(contentRight, nb.x + nb.w);
    contentBottom = std::max(contentBottom, botY + kZoneH + 20.0);
  }
  d.hasBottomRail = !botIds.isEmpty() && d.hasBus;
  d.trunkX = kLeft - 32.0;
  d.busX0 = d.hasBottomRail ? d.trunkX : kLeft - 22.0;
  double busEnd = std::max(contentRight, d.busX0 + 40.0) + 10.0;
  for (int k = 0; k < topIds.size(); ++k) {
    const NodeBox& nb = d.nodes[topIds[k]];
    busEnd = std::max(busEnd, nb.x + nb.w / 2.0);
  }
  d.busX1 = busEnd;
  d.busY = d.hasBus ? kBusY : 0.0;
  d.railEndX = busEnd;
  d.width = std::max(kMinW, std::max(contentRight, busEnd) + kLeft);
  const double bottom = std::max(contentBottom, d.pipeBottom) + 70.0;
  d.height = std::max(kMinH, bottom);
  d.footerY = d.height - 18.0;
}

}  // namespace dsvg
}  // namespace top
