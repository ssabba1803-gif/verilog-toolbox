#include "verify/SlangShared.h"

#ifdef TOP_VERIFY_HAS_SLANG

namespace top::verify::slangdetail {
namespace resdetail {

QString bitKey(const ConnBit& b) {
  return b.net + "#" + QString::number(b.bit);
}

// 연속 assign을 따라가 입력 포트가 보는 구동원(또는 출력 포트가 닿는
// 목적지) 비트를 찾는다. 최대 12단계.
ConnBit resolveOne(ConnBit b, bool isInput, const AssignMaps& maps) {
  for (int depth = 0; depth < 12; ++depth) {
    if (b.kind != ConnBit::Net) { return b; }
    const QHash<QString, ConnBit>& map =
        isInput ? maps.driverOf : maps.sinkOf;
    const auto it = map.constFind(bitKey(b));
    if (it == map.constEnd()) { return b; }
    b = it.value();
  }
  return b;
}

}  // namespace resdetail

void resolveBits(QVector<ConnBit>& bits, bool isInput, const AssignMaps& maps) {
  for (ConnBit& b : bits) {
    b = resdetail::resolveOne(b, isInput, maps);
  }
}

QString relName(const QString& path, const QString& rootPath) {
  const QString prefix = rootPath + ".";
  if (!path.startsWith(prefix)) { return path; }
  return path.mid(prefix.size());
}

}  // namespace top::verify::slangdetail
#endif
