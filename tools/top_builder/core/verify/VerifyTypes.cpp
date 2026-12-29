#include "verify/VerifyTypes.h"

namespace top::verify {

QString statusKey(Status s) {
  switch (s) {
    case Status::Pass: return QStringLiteral("PASS");
    case Status::Missing: return QStringLiteral("MISSING");
    case Status::Extra: return QStringLiteral("EXTRA");
    case Status::Bit: return QStringLiteral("BIT");
    case Status::Net: return QStringLiteral("NET");
    case Status::Dir: return QStringLiteral("DIR");
    case Status::Width: return QStringLiteral("WIDTH");
    case Status::Const: return QStringLiteral("CONST");
    case Status::Multi: return QStringLiteral("MULTI");
    case Status::Undriven: return QStringLiteral("UNDRIVEN");
    case Status::Manual: return QStringLiteral("MANUAL");
    case Status::Skip: return QStringLiteral("SKIP");
  }
  return QStringLiteral("?");
}

QString statusLabel(Status s) {
  switch (s) {
    case Status::Pass: return QStringLiteral("통과");
    case Status::Missing: return QStringLiteral("누락");
    case Status::Extra: return QStringLiteral("추가");
    case Status::Bit: return QStringLiteral("비트 불일치");
    case Status::Net: return QStringLiteral("네트 불일치");
    case Status::Dir: return QStringLiteral("방향 불일치");
    case Status::Width: return QStringLiteral("폭 불일치");
    case Status::Const: return QStringLiteral("상수 불일치");
    case Status::Multi: return QStringLiteral("다중 구동");
    case Status::Undriven: return QStringLiteral("구동 없음");
    case Status::Manual: return QStringLiteral("수동 확인");
    case Status::Skip: return QStringLiteral("미검증");
  }
  return QString();
}

bool statusIsFail(Status s) {
  return s != Status::Pass && s != Status::Manual && s != Status::Skip;
}

int statusIndex(Status s) { return static_cast<int>(s); }

}  // namespace top::verify
