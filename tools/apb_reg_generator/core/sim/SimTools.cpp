#include "sim/SimRunner.h"
#include <QStandardPaths>

namespace apb {
namespace sim {

SimTools locateSimTools() {
  SimTools tools;
  tools.iverilog = QStandardPaths::findExecutable("iverilog");
  tools.vvp = QStandardPaths::findExecutable("vvp");
  tools.ok = !tools.iverilog.isEmpty() && !tools.vvp.isEmpty();
  return tools;
}

QString missingToolsMessage() {
  return QStringLiteral(
      "이 PC에 Icarus Verilog(iverilog/vvp)가 없어 시뮬레이션을 실행할 수 "
      "없습니다.\n무료 설치: OSS CAD Suite 또는 Icarus Verilog");
}

SimRunResult missingToolsResult() {
  SimRunResult res;
  res.title = "시뮬레이션 실행 불가";
  res.log = missingToolsMessage();
  return res;
}

}  // namespace sim
}  // namespace apb
