#pragma once
#include <QString>
#include "parser/TextRules.h"
#include "types/BypassTypes.h"

namespace bypasstest {

inline bypass::BypassPort mkPort(const QString& dir,
                                 const QString& width,
                                 const QString& name,
                                 const QString& spec = "") {
  bypass::BypassPort p;
  p.direction = dir;
  p.bitDepth = width;
  p.signal = name;
  p.bypassSpec = spec;
  if (bypass::isAllDigits(width)) {
    p.widthKnown = true;
    p.width = width.toInt();
  } else {
    p.widthKnown = false;
    p.widthExpr = width;
  }
  return p;
}

inline bypass::Design sampleDesign() {
  bypass::Design d;
  d.moduleName = "m";
  d.sourceFile = "/tmp/m_ports.xlsx";
  d.fromExcel = true;
  d.ports = {mkPort("input", "1", "clk"),
             mkPort("input", "8", "a"),
             mkPort("input", "4", "b"),
             mkPort("output", "8", "y", "a"),
             mkPort("output", "1", "pready"),
             mkPort("output", "4", "z"),
             mkPort("output", "8", "v", "8'hA5")};
  return d;
}

inline bool hasError(const QVector<bypass::SourceError>& errs,
                     const QString& needle) {
  for (const bypass::SourceError& e : errs) {
    if (e.cause.contains(needle)) { return true; }
  }
  return false;
}

}  // namespace bypasstest
