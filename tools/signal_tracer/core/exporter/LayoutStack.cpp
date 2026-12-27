#include "LayoutInternal.h"

namespace sig {

// 열 안에 slots개 상자를 세로 가운데 정렬로 배치할 때의 시작 y·높이.
StackGeom stackGeom(int slots, double gap, double maxH) {
  StackGeom g;
  g.slots = slots;
  g.gap = gap;
  if (slots <= 0) {
    g.startY = lay::kContentTop;
    return g;
  }
  double total = lay::kContentBottom - lay::kContentTop;
  double h = (total - gap * (slots - 1)) / slots;
  g.boxH = h > maxH ? maxH : h;
  double used = g.boxH * slots + gap * (slots - 1);
  g.startY = lay::kContentTop + (total - used) / 2.0;
  return g;
}

}  // namespace sig
