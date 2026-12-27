#include <algorithm>
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"
#include "validator/NetInternal.h"
#include "validator/NetSliceWidthInternal.h"

namespace top {
namespace netdetail {
namespace widthdetail {
namespace {

bool portWidth(const QString& bitDepth, int& w) {
  return smallIntValue(bitDepth.trimmed(), kMaxPortWidth, w) && w >= 1;
}

QString sliceLabel(const NetInfo& net, const NetUse& use) {
  return net.name + sliceSuffixText(true, use.sliceHi, use.sliceLo);
}

}  // namespace

bool typeMismatch(const NetInfo& net, const NetUse& use,
                  QVector<SourceError>& errors) {
  if (use.topType == net.topType) { return false; }
  addNetError(errors, use.fileName, use.excelRow, "D",
      QString("동일 Top Net Name '%1'의 Top Type이 '%2'와 '%3'로 서로 "
              "다릅니다.").arg(net.name, net.topType, use.topType),
      "같은 네트에 연결된 모든 행의 Top Type을 하나로 맞추세요.");
  return true;
}

bool slicedUse(const NetInfo& net, const NetUse& use, int& spanHi,
               QVector<SourceError>& errors) {
  const int sw = use.sliceHi - use.sliceLo + 1;
  int w = 0;
  if (!portWidth(use.bitDepth, w)) {
    addNetError(errors, use.fileName, use.excelRow, "B",
        QString("Bit Depth '%1'은(는) 정수가 아니어서 비트 슬라이스 %2"
                "(%3비트)와 폭을 맞출 수 없습니다.")
            .arg(use.bitDepth, sliceLabel(net, use)).arg(sw),
        "비트 슬라이스를 쓰는 포트는 Bit Depth를 정수(예: 8)로 적으세요.");
    return false;
  }
  if (sw != w) {
    addNetError(errors, use.fileName, use.excelRow, "D",
        QString("포트 폭 %1비트 vs 슬라이스 %2 %3비트 불일치.")
            .arg(w).arg(sliceLabel(net, use)).arg(sw),
        QString("슬라이스 비트 수를 포트 폭 %1비트에 맞추세요(예: %2).")
            .arg(w).arg(net.name + sliceSuffixText(true, w - 1, 0)));
    return false;
  }
  spanHi = std::max(spanHi, use.sliceHi);
  return true;
}

bool plainUse(const NetInfo& net, const NetUse& use, bool& havePlain,
              int& plainW, int& spanHi, QVector<SourceError>& errors) {
  int w = 0;
  if (!portWidth(use.bitDepth, w)) {
    addNetError(errors, use.fileName, use.excelRow, "B",
        QString("Bit Depth '%1'인 행은 비트 슬라이스와 함께 쓸 수 없습니다.")
            .arg(use.bitDepth),
        "슬라이스와 같은 네트에 연결된 행은 Bit Depth를 정수로 적으세요.");
    return false;
  }
  if (havePlain && plainW != w) {
    addNetError(errors, use.fileName, use.excelRow, "B",
        QString("동일 Top Net Name '%1'의 Bit Depth가 '%2'와 '%3'로 서로 "
                "다릅니다.").arg(net.name).arg(plainW).arg(w),
        "같은 네트에 연결된 모든 행의 Bit Depth를 같게 맞추세요.");
    return false;
  }
  havePlain = true;
  plainW = w;
  spanHi = std::max(spanHi, w - 1);
  return true;
}

}  // namespace widthdetail
}  // namespace netdetail
}  // namespace top
