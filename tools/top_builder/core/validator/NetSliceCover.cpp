#include "validator/NetSliceInternal.h"
#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

void checkSlicedNet(const NetInfo& net, QVector<SourceError>& errors) {
  const int bits = net.spanHi + 1;
  QVector<char> drv(bits, 0);
  QVector<char> load(bits, 0);
  QVector<UseSpan> spans;
  QVector<int> driverIdx;
  for (int i = 0; i < net.uses.size(); ++i) {
    const NetUse& use = net.uses.at(i);
    const UseSpan s = spanOf(use);
    spans.append(s);
    if (use.subDirection == "output") {
      driverIdx.append(i);
      markSpan(s, drv);
    } else {
      markSpan(s, load);
    }
  }
  checkDriverOverlap(net, spans, driverIdx, errors);
  checkBitCoverage(net, drv, load, errors);
}

}  // namespace netdetail
}  // namespace top
