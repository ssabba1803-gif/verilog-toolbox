#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

void checkWireNet(const NetInfo& net, QVector<SourceError>& errors) {
  const int drivers = countSubDir(net, QStringLiteral("output"));
  const int loads = countSubDir(net, QStringLiteral("input"));
  if (drivers == 0) {
    reportAtFirst(net, errors,
        QString("wire '%1'에 드라이버(서브모듈 output)가 없습니다.")
            .arg(net.name),
        "이 wire를 구동하는 서브모듈 output 행을 추가하거나 다른 네트 "
        "이름을 쓰세요.");
  }
  if (drivers > 1) {
    reportAtFirst(net, errors,
        QString("wire '%1'에 드라이버가 %2개(다중 드라이버)입니다.")
            .arg(net.name).arg(drivers),
        "드라이버는 하나만 남기고 나머지는 다른 네트 이름으로 나누세요.");
  }
  if (loads == 0) {
    reportAtFirst(net, errors,
        QString("wire '%1'에 로드(서브모듈 input)가 없습니다(한쪽만 연결된 "
                "wire).").arg(net.name),
        "이 wire를 쓰는 서브모듈 input 행을 추가하거나, 이 신호를 Top "
        "input/output 포트로 바꾸세요.");
  }
}

}  // namespace netdetail
}  // namespace top
