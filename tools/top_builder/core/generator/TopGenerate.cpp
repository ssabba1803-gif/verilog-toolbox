#include "generator/TopGenerator.h"
#include "generator/GenConcat.h"
#include "generator/GenFormat.h"
#include "parser/TopNameRule.h"

namespace top {
namespace {
bool buildPortLines(const QVector<NetInfo>& nets, QStringList& ports,
                    QStringList& wires, QString& error) {
  QStringList inputs;
  QStringList outputs;
  for (const NetInfo& net : nets) {
    if (net.topType == "input") {
      inputs.append(gen::portDecl(net.topType, net.bitDepth, net.name));
      continue;
    }
    if (net.topType == "output") {
      outputs.append(gen::portDecl(net.topType, net.bitDepth, net.name));
      continue;
    }
    if (isWireNetType(net.topType)) {
      wires.append(gen::wireDecl(net.bitDepth, net.name));
    }
  }
  ports = inputs + outputs;
  if (!ports.isEmpty()) { return true; }
  error = "Top 모듈에 선언할 input/output 포트가 없습니다.";
  return false;
}
}  // namespace

bool generateTop(const QString& topName, const QVector<ModuleSource>& modules,
                 const QVector<NetInfo>& nets, const QStringList& params,
                 QString& code, QString& error) {
  code.clear();
  error.clear();
  const QString top = topName.trimmed();
  const QString nameErr = topModuleNameError(top);
  if (!nameErr.isEmpty()) { error = nameErr; return false; }
  if (modules.isEmpty()) {
    error = "조립할 su<숫자>_<모듈명>.xlsx 모듈이 없습니다.";
    return false;
  }
  QStringList ports;
  QStringList wires;
  if (!buildPortLines(nets, ports, wires, error)) { return false; }
  const gen::ConcatOutput cat = gen::planConcat(modules, nets);
  for (const QString& w : cat.wireLines) { wires << w; }
  QString out = gen::headerComment(top, modules, params);
  out += QString("module %1 (\n").arg(top);
  out += ports.join(",\n");
  out += "\n);\n";
  if (!wires.isEmpty()) {
    out += "\n";
    out += wires.join("\n") + "\n";
  }
  if (!cat.assignLines.isEmpty()) {
    out += cat.assignLines.join("\n") + "\n";
  }
  out += "\n";
  for (const ModuleSource& m : modules) {
    out += gen::instanceBlock(m, cat.wireByRow);
  }
  out += "endmodule\n";
  code = out;
  return true;
}

}  // namespace top
