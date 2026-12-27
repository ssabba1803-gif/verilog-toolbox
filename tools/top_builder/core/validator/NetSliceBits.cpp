#include <QStringList>
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"
#include "validator/NetSliceInternal.h"

namespace top {
namespace netdetail {

UseSpan spanOf(const NetUse& use) {
  UseSpan s;
  if (use.sliced) {
    s.lo = use.sliceLo;
    s.hi = use.sliceHi;
    return s;
  }
  int w = 0;
  if (!smallIntValue(use.bitDepth.trimmed(), kMaxPortWidth, w)) { w = 1; }
  s.lo = 0;
  s.hi = w - 1;
  return s;
}

void markSpan(const UseSpan& s, QVector<char>& cov) {
  for (int b = s.lo; b <= s.hi && b < cov.size(); ++b) {
    if (b >= 0) { cov[b] = 1; }
  }
}

QString missingText(const QVector<char>& cov) {
  QStringList out;
  int hi = static_cast<int>(cov.size()) - 1;
  while (hi >= 0) {
    if (cov[hi] != 0) { --hi; continue; }
    int lo = hi;
    while (lo > 0 && cov[lo - 1] == 0) { --lo; }
    out << bitRangeText(hi, lo);
    hi = lo - 1;
  }
  return out.join(", ");
}

QString useRef(const NetUse& use) {
  const QString who = use.instanceName.isEmpty() ? use.fileName
                                                 : use.instanceName;
  return QString("%1 %2행").arg(who).arg(use.excelRow);
}

}  // namespace netdetail
}  // namespace top
