#pragma once
#include <QString>
#include "types/TopModel.h"

namespace bypasstop {

inline top::InputRow row(int r, const QString& dir, const QString& width,
                         const QString& sig, const QString& net,
                         const QString& type) {
  top::InputRow x;
  x.excelRow = r;
  x.direction = dir;
  x.bitDepth = width;
  x.signal = sig;
  x.topNet = net;
  x.topType = type;
  x.valid = true;
  x.isNet = true;
  return x;
}

inline top::ModuleSource fifoDef() {
  top::ModuleSource m;
  m.index = 1;
  m.moduleName = "fifo";
  m.instanceName = "su1_fifo";
  m.fileName = "su1_fifo.xlsx";
  m.rows = {row(2, "input", "1", "clk", "clk", "input"),
            row(3, "input", "8", "din", "data_in", "input"),
            row(4, "output", "8", "dout", "data_out", "output")};
  return m;
}

}  // namespace bypasstop
