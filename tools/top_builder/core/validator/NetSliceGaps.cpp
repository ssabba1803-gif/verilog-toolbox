#include "validator/NetInternal.h"
#include "validator/NetSliceInternal.h"

namespace top {
namespace netdetail {
namespace {

void checkInputBits(const NetInfo& net, const QString& missingLoad,
                    QVector<SourceError>& errors) {
  for (const NetUse& use : net.uses) {
    if (use.subDirection != "output") { continue; }
    addNetError(errors, use.fileName, use.excelRow, "D",
        QString("Top Type이 input인 네트 '%1'에 서브모듈 output이 물려 "
                "있습니다.").arg(net.name),
        "이 행의 Top Type을 wire 또는 output으로 바꾸거나 다른 네트 "
        "이름을 쓰세요.");
  }
  if (missingLoad.isEmpty()) { return; }
  reportAtFirst(net, errors,
      QString("Top input '%1'의 비트 %2에 연결된 서브모듈 input이 없습니다"
              "(한쪽만 연결된 부분 비트).").arg(net.name, missingLoad),
      "빠진 비트를 쓰는 input 행을 추가하거나 슬라이스 범위를 맞추세요.");
}

void checkOutputBits(const NetInfo& net, const QString& missingDrv,
                     QVector<SourceError>& errors) {
  if (missingDrv.isEmpty()) { return; }
  reportAtFirst(net, errors,
      QString("Top output '%1'의 비트 %2에 드라이버(서브모듈 output)가 "
              "없습니다.").arg(net.name, missingDrv),
      "빠진 비트를 구동하는 output 행을 추가하거나 슬라이스 범위를 "
      "맞추세요.");
}

void checkWireBits(const NetInfo& net, const QString& missingDrv,
                   const QString& missingLoad,
                   QVector<SourceError>& errors) {
  if (!missingDrv.isEmpty()) {
    reportAtFirst(net, errors,
        QString("wire '%1'의 비트 %2에 드라이버(서브모듈 output)가 없습니다.")
            .arg(net.name, missingDrv),
        "빠진 비트를 구동하는 output 행을 추가하거나 다른 네트 이름을 "
        "쓰세요.");
  }
  if (missingLoad.isEmpty()) { return; }
  reportAtFirst(net, errors,
      QString("wire '%1'의 비트 %2에 로드(서브모듈 input)가 없습니다"
              "(한쪽만 연결된 부분 비트).").arg(net.name, missingLoad),
      "빠진 비트를 쓰는 input 행을 추가하거나 다른 네트 이름을 쓰세요.");
}

}  // namespace

void checkBitCoverage(const NetInfo& net, const QVector<char>& drv,
                      const QVector<char>& load,
                      QVector<SourceError>& errors) {
  const QString missingDrv = missingText(drv);
  const QString missingLoad = missingText(load);
  if (net.topType == "input") {
    checkInputBits(net, missingLoad, errors);
    return;
  }
  if (net.topType == "output") {
    checkOutputBits(net, missingDrv, errors);
    return;
  }
  if (isWireNetType(net.topType)) {
    checkWireBits(net, missingDrv, missingLoad, errors);
  }
}

}  // namespace netdetail
}  // namespace top
