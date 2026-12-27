#include "validator/NetInternal.h"
#include "validator/NetSliceWidthInternal.h"

namespace top {
namespace netdetail {

// 모든 사용처를 덮는 선언 폭을 정한다. 예: bus[7:0]과 bus[15:8] →
// spanHi=15, bitDepth="16" → Top 선언 [15:0].
bool finalizeSlicedNet(NetInfo& net, QVector<SourceError>& errors) {
  using namespace widthdetail;
  bool ok = true;
  int spanHi = 0;
  bool havePlain = false;
  int plainW = 0;
  for (const NetUse& use : net.uses) {
    if (typeMismatch(net, use, errors)) { ok = false; continue; }
    const bool good = use.sliced
        ? slicedUse(net, use, spanHi, errors)
        : plainUse(net, use, havePlain, plainW, spanHi, errors);
    if (!good) { ok = false; }
  }
  if (!ok) { return false; }
  net.spanHi = spanHi;
  net.bitDepth = QString::number(spanHi + 1);
  return true;
}

}  // namespace netdetail
}  // namespace top
