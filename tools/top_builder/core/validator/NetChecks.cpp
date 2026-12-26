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

}  // namespace netdetail
}  // namespace top
