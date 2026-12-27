#include "generator/TbGenerator.h"
#include <QStringList>
#include "generator/TbGenInternal.h"

namespace tb {

TbGenResult TbGenerator::generate(const TbDesign& design,
                                  const TbGenOptions& options) {
  TbGenResult res;
  const gen::Detected d = gen::detectPorts(design, options, res.error);
  if (!res.error.isEmpty()) { return res; }
  res.clockName = d.clock != nullptr ? d.clock->name : QString();
  res.resetName = d.reset != nullptr ? d.reset->name : QString();
  res.resetActiveLow = d.resetActiveLow;
  QStringList lines;
  lines << gen::moduleLines(design, d);
  lines << "";
  lines << gen::instanceLines(design);
  lines << gen::initialLines(design, d);
  lines << gen::taskLines(design, d);
  lines << "endmodule";
  res.code = lines.join("\n") + "\n";
  res.ok = true;
  return res;
}

QString TbGenerator::buildStub(const TbDesign& design) {
  QStringList lines;
  lines << "`timescale 1ns/1ps";
  lines << QString("// Lint 확인용 DUT 껍데기 — 실제 설계가 아닙니다 (%1)")
               .arg(design.moduleName);
  if (design.parameters.isEmpty()) {
    lines << QString("module %1 (").arg(design.moduleName);
  } else {
    lines << QString("module %1 #(").arg(design.moduleName);
    QStringList params;
    for (const QString& p : design.parameters) {
      params << QString("  parameter %1 = 8").arg(p);
    }
    lines << params.join(",\n");
    lines << ") (";
  }
  QStringList ports;
  for (const TbPort& p : design.ports) {
    ports << gen::stubPortLine(p);
  }
  lines << ports.join(",\n");
  lines << ");";
  for (const TbPort& p : design.ports) {
    if (p.isOutput()) { lines << QString("  assign %1 = 0;").arg(p.name); }
  }
  lines << "endmodule";
  return lines.join("\n") + "\n";
}

}  // namespace tb
