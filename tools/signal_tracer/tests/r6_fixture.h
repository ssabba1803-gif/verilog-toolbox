#pragma once
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <string>
#include "api/HierarchyExtractor.h"

namespace r6st {

inline bool writeFile(const QString& dir, const QString& rel,
                      const std::string& text) {
  const QString path = dir + "/" + rel;
  QDir().mkpath(QFileInfo(path).absolutePath());
  QFile f(path);
  if (!f.open(QIODevice::WriteOnly)) { return false; }
  const qint64 n = static_cast<qint64>(text.size());
  return f.write(text.data(), n) == n;
}

inline hv::HierarchyResult extract(const QString& dir,
                                   const std::string& top = "") {
  hv::ScanConfig cfg;
  cfg.inputs = {dir.toStdString()};
  cfg.topModule = top;
  return hv::extractHierarchy(cfg);
}

inline const char* leafSrc() {
  return "module leaf(input logic a, output logic y);\n"
         "  logic internal_sig;\n"
         "  assign internal_sig = a;\n"
         "  assign y = internal_sig;\nendmodule\n";
}

inline const char* topSrc() {
  return "module top(input logic clk, input logic a, output logic y);\n"
         "  genvar i;\n"
         "  generate for (i=0;i<2;i++) begin : g\n"
         "    leaf u_l (.a(a), .y(y));\n"
         "  end endgenerate\n"
         "  wire \\sig[0] ;\n"
         "  leaf \\u_e[0] (.a(\\sig[0] ), .y());\n"
         "endmodule\n";
}

}  // namespace r6st
