#pragma once
#include <QFile>
#include <QTemporaryDir>
#include "generator/TbGenerator.h"
#include "parser/TbVpeParser.h"

namespace r6tb {
inline tb::TbPort mk(const QString& name, const QString& dir, int width = 1) {
  tb::TbPort p;
  p.name = name;
  p.direction = dir;
  p.width = width;
  p.widthKnown = true;
  return p;
}
inline tb::TbDesign oneReset(const QString& resetName) {
  tb::TbDesign d;
  d.moduleName = "m";
  d.ports << mk("clk", "input") << mk(resetName, "input")
          << mk("y", "output");
  return d;
}
inline bool parseTemp(const QString& text, tb::TbDesign& d) {
  QTemporaryDir tmp;
  if (!tmp.isValid()) { return false; }
  const QString path = tmp.path() + "/dut.v";
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  f.write(text.toUtf8());
  f.close();
  QString err;
  return tb::parseVerilogFile(path, d, err);
}
}  // namespace r6tb

