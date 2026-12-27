#include <QSet>
#include "parser/TokenRules.h"
#include "validator/NetInternal.h"

namespace top {
namespace netdetail {

bool checkTypeAndWidth(const NetInfo& net, QVector<SourceError>& errors) {
  bool problem = false;
  for (const NetUse& use : net.uses) {
    if (use.topType != net.topType) {
      addNetError(errors, use.fileName, use.excelRow, "D",
          QString("동일 Top Net Name '%1'의 Top Type이 '%2'와 '%3'로 서로 "
                  "다릅니다.").arg(net.name, net.topType, use.topType),
          "같은 네트에 연결된 모든 행의 Top Type을 하나로 맞추세요.");
      problem = true;
    }
    if (!sameBitDepth(use.bitDepth, net.bitDepth)) {
      addNetError(errors, use.fileName, use.excelRow, "B",
          QString("동일 Top Net Name '%1'의 Bit Depth가 '%2'와 '%3'로 서로 "
                  "다릅니다.").arg(net.name, net.bitDepth, use.bitDepth),
          "같은 네트에 연결된 모든 행의 Bit Depth를 같게 맞추세요.");
      problem = true;
    }
  }
  return problem;
}

// 네트 이름이 모듈 인스턴스 이름(u_su1_fifo 등)과 같으면 생성된 Top 모듈
// 안에서 wire/port와 인스턴스가 같은 이름을 두 번 선언하게 된다.
void checkNetNameClashes(const QVector<NetInfo>& nets,
                         const QVector<ModuleSource>& modules,
                         QVector<SourceError>& errors) {
  QSet<QString> instances;
  for (const ModuleSource& m : modules) {
    if (!m.instanceName.isEmpty()) { instances.insert(m.instanceName); }
  }
  for (const NetInfo& net : nets) {
    if (!instances.contains(net.name)) { continue; }
    reportAtFirst(net, errors,
        QString("Top Net Name '%1'이(가) 모듈 인스턴스 이름과 같아 선언이 "
                "충돌합니다.").arg(net.name),
        "인스턴스 이름을 바꾸거나 네트 이름·su 번호·모듈명을 바꾸세요.",
        toolbox::ErrorTarget::Settings);
  }
}

// Top Net Name이 Bit Depth 폭 식의 파라미터 이름과 같으면 Top 모듈에
// parameter와 포트·wire를 같은 이름으로 선언하게 된다.
void checkParamNameClashes(const QVector<NetInfo>& nets,
                           const QStringList& params,
                           QVector<SourceError>& errors) {
  for (const NetInfo& net : nets) {
    if (!params.contains(net.name)) { continue; }
    reportAtFirst(net, errors,
        QString("Top Net Name '%1'이(가) Bit Depth 폭 식의 파라미터 이름과 "
                "같아 선언이 충돌합니다.").arg(net.name),
        "네트 이름이나 Bit Depth의 파라미터 이름을 다르게 바꾸세요.");
  }
}

}  // namespace netdetail
}  // namespace top
