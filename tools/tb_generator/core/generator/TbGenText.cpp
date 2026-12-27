#include <QStringList>
#include "generator/TbGenInternal.h"

namespace tb {
namespace gen {
namespace {

QString rangePad(const TbPort& p) {
  const QString r = p.declRange();
  return r.isEmpty() ? QString() : r + " ";
}

}  // namespace

QString declLine(const TbPort& port, const QString& kind) {
  return QString("  %1 %2%3;").arg(kind, rangePad(port), port.name);
}

QString moduleLines(const TbDesign& design, const Detected& d) {
  QStringList lines;
  lines << "`timescale 1ns/1ps";
  lines << "";
  lines << QString("// 자동 생성 테스트벤치 틀 — module %1").arg(
      design.moduleName);
  lines << QString("module tb_%1;").arg(design.moduleName);
  lines << "  parameter CLK_PERIOD = 10;";
  for (const QString& name : design.parameters) {
    lines << QString("  parameter %1 = 8;").arg(name);
  }
  lines << "";
  for (const TbPort& p : design.ports) {
    QString note;
    if (d.clock == &p) { note = "  // 클럭"; }
    else if (d.reset == &p) {
      note = d.resetActiveLow ? "  // 리셋 (0이면 동작)"
                              : "  // 리셋 (1이면 동작)";
    }
    const QString kind = p.isInput() ? QStringLiteral("reg")
                                     : QStringLiteral("wire");
    lines << QString("%1%2").arg(declLine(p, kind), note);
  }
  if (d.clock == nullptr) { lines << "  reg tb_clk;"; }
  return lines.join("\n");
}

QString instanceLines(const TbDesign& design) {
  QStringList conns;
  for (const TbPort& p : design.ports) {
    conns << QString("    .%1(%1)").arg(p.name);
  }
  QStringList lines;
  lines << QString("  %1 dut (").arg(design.moduleName);
  lines << conns.join(",\n");
  lines << "  );";
  return lines.join("\n");
}

QString stubPortLine(const TbPort& port) {
  const QString dir = port.isInput() ? QStringLiteral("input ")
                                     : (port.isOutput() ? QStringLiteral(
                                            "output ") : QStringLiteral(
                                            "inout "));
  return QString("  %1 wire %2%3").arg(dir, rangePad(port), port.name);
}

}  // namespace gen
}  // namespace tb
