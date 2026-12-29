#include "generator/TopGenerator.h"
#include <QStringList>
#include "generator/GenAlign.h"
#include "generator/GenConcat.h"
#include "generator/GenDecls.h"
#include "generator/GenFpga.h"
#include "generator/GenFormat.h"
#include "parser/TopNameRule.h"

namespace top {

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
  const QHash<QString, QString> comments = gen::buildNetComments(nets);
  QString portText;
  if (!gen::emitPortsText(nets, comments, portText, error)) { return false; }
  const gen::ConcatOutput cat = gen::planConcat(modules, nets);
  QString wireText;
  const bool hasWires = gen::emitWiresText(nets, cat, comments, wireText);
  QString out = gen::headerComment(top, modules, params);
  out += QString("module %1 (\n").arg(top);
  out += portText;
  out += "\n);\n";
  if (hasWires) {
    out += "\n";
    out += wireText + "\n";
  }
  const QStringList bases = gen::resetReplBases(modules);
  if (!bases.isEmpty()) {
    bool ambiguous = false;
    const QString clk = gen::resetClockName(nets, &ambiguous);
    out += "\n";
    for (const QString& base : bases) { out += gen::resetReplBlock(base, clk); }
  }
  if (!cat.assignLines.isEmpty()) {
    out += cat.assignLines.join("\n") + "\n";
  }
  out += "\n";
  for (const ModuleSource& m : modules) {
    const QString block = gen::instanceBlock(m, cat.wireByRow, comments, error);
    if (!error.isEmpty()) { code.clear(); return false; }
    out += block;
  }
  out += "endmodule\n";
  code = out;
  return true;
}

}  // namespace top
