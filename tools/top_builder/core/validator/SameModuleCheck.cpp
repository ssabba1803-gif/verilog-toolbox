#include <QMap>
#include "parser/TokenRules.h"
#include "validator/ModuleSignalInternal.h"

namespace top {
namespace mscdetail {
namespace {

struct PortSig {
  QString direction;
  QString bitDepth;
};

QMap<QString, PortSig> signature(const ModuleSource& m) {
  QMap<QString, PortSig> out;
  for (const InputRow& r : m.rows) {
    if (!r.valid) { continue; }
    out.insert(r.signal, PortSig{r.direction, r.bitDepth});
  }
  return out;
}

QString diffText(const QMap<QString, PortSig>& a,
                 const QMap<QString, PortSig>& b) {
  for (auto it = a.constBegin(); it != a.constEnd(); ++it) {
    const auto other = b.constFind(it.key());
    if (other == b.constEnd()) {
      return QString("신호 '%1'이(가) 한쪽에만 있습니다").arg(it.key());
    }
    if (other->direction == it->direction &&
        sameBitDepth(other->bitDepth, it->bitDepth)) {
      continue;
    }
    return QString("신호 '%1'의 방향 또는 폭이 서로 다릅니다").arg(it.key());
  }
  for (auto it = b.constBegin(); it != b.constEnd(); ++it) {
    if (!a.contains(it.key())) {
      return QString("신호 '%1'이(가) 한쪽에만 있습니다").arg(it.key());
    }
  }
  return QString();
}

}  // namespace

// 같은 모듈명을 쓰는 su 파일들이 서로 다른 포트 목록을 담으면 실제 서브모듈
// 정의와 맞지 않는 인스턴스가 생기므로 조립 전에 막는다.
void checkSameModulePorts(const QVector<ModuleSource>& modules,
                          QVector<SourceError>& errors) {
  QMap<QString, int> firstIndex;
  for (int i = 0; i < modules.size(); ++i) {
    const ModuleSource& cur = modules.at(i);
    const auto found = firstIndex.constFind(cur.moduleName);
    if (found == firstIndex.constEnd()) {
      firstIndex.insert(cur.moduleName, i);
      continue;
    }
    const ModuleSource& first = modules.at(found.value());
    const QString diff = diffText(signature(first), signature(cur));
    if (diff.isEmpty()) { continue; }
    SourceError e;
    e.file = cur.fileName;
    e.cause = QString("같은 모듈 '%1'인데 %2와 포트 목록이 다릅니다: %3")
                  .arg(cur.moduleName, first.fileName, diff);
    e.action = "같은 모듈을 두 번 조립하면 포트 목록이 같아야 합니다. "
               "파일을 고치거나 다른 모듈 이름을 쓰세요.";
    errors.append(e);
  }
}

}  // namespace mscdetail
}  // namespace top
