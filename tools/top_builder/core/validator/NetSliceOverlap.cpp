#include <algorithm>
#include "parser/NetSlice.h"
#include "validator/NetInternal.h"
#include "validator/NetSliceInternal.h"

namespace top {
namespace netdetail {

void checkDriverOverlap(const NetInfo& net, const QVector<UseSpan>& spans,
                        const QVector<int>& drivers,
                        QVector<SourceError>& errors) {
  for (int a = 0; a < drivers.size(); ++a) {
    for (int b = a + 1; b < drivers.size(); ++b) {
      const UseSpan& sa = spans.at(drivers.at(a));
      const UseSpan& sb = spans.at(drivers.at(b));
      const int lo = std::max(sa.lo, sb.lo);
      const int hi = std::min(sa.hi, sb.hi);
      if (lo > hi) { continue; }
      const NetUse& earlier = net.uses.at(drivers.at(a));
      const NetUse& later = net.uses.at(drivers.at(b));
      addNetError(errors, later.fileName, later.excelRow, "D",
          QString("드라이버 충돌: Top Net '%1'의 비트 %2을(를) 다른 output과 "
                  "겹쳐 구동합니다(%3 ↔ %4).")
              .arg(net.name, bitRangeText(hi, lo), useRef(earlier),
                   useRef(later)),
          "겹치는 비트 슬라이스를 나누거나 다른 output을 다른 네트 이름으로 "
          "보내세요.");
    }
  }
}

}  // namespace netdetail
}  // namespace top
