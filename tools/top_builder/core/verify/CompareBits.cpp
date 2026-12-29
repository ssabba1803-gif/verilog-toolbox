#include "verify/CompareShared.h"

namespace top::verify {
namespace cmpdetail {

VerifyRow baseRow(const ExpPort& e) {
  VerifyRow r;
  r.instance = e.instance;
  r.moduleName = e.moduleName;
  r.port = e.port;
  r.dir = e.dir;
  r.kind = e.kind;
  r.file = e.file;
  r.excelRow = e.excelRow;
  return r;
}

Status constBitStatus(const QString& norm, const ConnBit& ab) {
  if (ab.kind == ConnBit::None) { return Status::Missing; }
  if (ab.kind == ConnBit::Net) { return Status::Const; }
  return ab.constNorm == norm ? Status::Pass : Status::Const;
}

Status bitStatus(const ExpPort& e, const ConnBit& ab, int b) {
  if (e.openNc) {
    return ab.kind == ConnBit::None ? Status::Pass : Status::Extra;
  }
  if (!e.bitConst[b].isEmpty()) {
    return constBitStatus(e.bitConst[b], ab);
  }
  if (ab.kind == ConnBit::None) { return Status::Missing; }
  if (ab.kind == ConnBit::Const) { return Status::Const; }
  if (ab.net != e.netName[b]) { return Status::Net; }
  if (ab.bit != e.netBit[b]) { return Status::Bit; }
  return Status::Pass;
}

QString passToken(const ExpPort& e, int b) {
  if (e.openNc) { return QStringLiteral("NC"); }
  if (!e.bitConst[b].isEmpty()) { return "C:" + e.bitConst[b]; }
  return "N:" + e.netName[b];
}

QString failMessage(Status st, const ExpPort& e, const ActualPort& ap,
                    int b) {
  const QString et = expectedBitText(e, b);
  const QString at = actualBitText(ap.bits.value(b));
  if (st == Status::Extra) { return "빈 자리에 연결됨: " + at; }
  if (st == Status::Missing) { return "연결 없음 — 기대 " + et; }
  if (st == Status::Bit) {
    return QString("비트 번호 다름: 기대 %1, 실제 %2").arg(et, at);
  }
  if (st == Status::Net) {
    return QString("다른 네트 연결: 기대 %1, 실제 %2").arg(et, at);
  }
  if (st == Status::Const) {
    return QString("상수 불일치: 기대 %1, 실제 %2").arg(et, at);
  }
  return QString();
}

}  // namespace cmpdetail
}  // namespace top::verify
