#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

void checkInputNet(const NetInfo& net, QVector<SourceError>& errors) {
  const int drivers = countSubDir(net, QStringLiteral("output"));
  if (drivers == 0) { return; }
  for (const NetUse& use : net.uses) {
    if (use.subDirection != "output") { continue; }
    addNetError(errors, use.fileName, use.excelRow, "D",
        QString("Top Type이 input인 네트 '%1'에 서브모듈 output이 물려 "
                "있습니다.").arg(net.name),
        "이 행의 Top Type을 wire 또는 output으로 바꾸거나 다른 네트 "
        "이름을 쓰세요.");
  }
}

void checkOutputNet(const NetInfo& net, QVector<SourceError>& errors) {
  const int drivers = countSubDir(net, QStringLiteral("output"));
  if (drivers == 1) { return; }
  if (drivers == 0) {
    reportAtFirst(net, errors,
        QString("Top Type이 output인 네트 '%1'에 드라이버(서브모듈 output)가 "
                "없습니다.").arg(net.name),
        "서브모듈 output을 정확히 하나 연결하세요.");
    return;
  }
  reportAtFirst(net, errors,
      QString("Top Type이 output인 네트 '%1'의 드라이버가 %2개(다중 "
              "드라이버)입니다.").arg(net.name).arg(drivers),
      "서브모듈 output은 정확히 하나만 연결하세요.");
}

}  // namespace netdetail
}  // namespace top
